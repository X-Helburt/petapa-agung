/* Jenova C++ Node Base Script (Meteora) */

#include <Godot/godot.hpp>
#include <Godot/classes/character_body2d.hpp>
#include <Godot/classes/animated_sprite2d.hpp>
#include <Godot/classes/area2d.hpp>
#include <Godot/classes/collision_shape2d.hpp>
#include <Godot/classes/node.hpp>
#include <Godot/classes/node2d.hpp>
#include <Godot/classes/scene_tree.hpp>
#include <Godot/classes/texture_progress_bar.hpp>
#include <Godot/variant/variant.hpp>
#include <unordered_map>
#include "scripe/state org/orgIdle.hpp"
#include "scripe/state org/orgStates.hpp"

using namespace godot;
using namespace jenova::sdk;

namespace
{
	struct OrgRuntimeState
	{
		int health = 30;
		int damage = 5;
		bool invulnerable = false;
		bool dead = false;
		int ai_state = 0;
		double invulnerable_time = 0.0;
		double attack_cooldown = 0.0;
		double attack_active_time = 0.0;
	};

	std::unordered_map<CharacterBody2D*, OrgRuntimeState> org_states;

	constexpr double ORG_SPEED = 154.78;
	constexpr double ORG_ATTACK_RANGE = 28.0;
	constexpr double ORG_ATTACK_COOLDOWN = 0.9;
	constexpr double ORG_ATTACK_ACTIVE_TIME = 0.18;
	constexpr int ORG_MAX_HEALTH = 30;
	constexpr double ORG_DETECTION_RADIUS = 171.29214;

	void atur_hitbox_serang(Area2D* area, CollisionShape2D* shape, bool aktif)
	{
		if (area)
		{
			area->set_deferred("monitoring", aktif);
			area->set_deferred("monitorable", aktif);
		}
		if (shape) shape->set_deferred("disabled", !aktif);
	}

	void mainkan_animasi_idle(AnimatedSprite2D* sprite)
	{
		if (sprite && sprite->get_animation() != StringName("idle org"))
			sprite->play("idle org");
	}
}

JENOVA_SCRIPT_BEGIN

void OnReady(Caller* instance)
{
	auto* org = GetSelf<CharacterBody2D>(instance);
	if (!org) return;
	auto& state = org_states[org];
	state = OrgRuntimeState{};

	auto* bar_darah = org->get_node<TextureProgressBar>("darah");
	auto* attack_box = org->get_node<Area2D>("AttackBox");
	auto* attack_shape = org->get_node<CollisionShape2D>("AttackBox/CollisionShape2D");

	state.health = ORG_MAX_HEALTH;
	state.damage = 5;
	org->set_meta("damage_musuh", state.damage);
	state.invulnerable = false;
	state.dead = false;
	state.invulnerable_time = 0.0;
	state.attack_cooldown = 0.0;
	state.attack_active_time = 0.0;
	state.ai_state = static_cast<int>(ORG_IDLE_STATE);

	if (bar_darah)
	{
		bar_darah->set_max(ORG_MAX_HEALTH);
		bar_darah->set_value(state.health);
		bar_darah->hide();
	}

	// Serangan harus mati saat permainan baru dimulai.
	atur_hitbox_serang(attack_box, attack_shape, false);
	mainkan_animasi_idle(org->get_node<AnimatedSprite2D>("AnimatedSprite2D"));
}

void OnDestroy(Caller* instance)
{
	auto* org = GetSelf<CharacterBody2D>(instance);
	if (org) org_states.erase(org);
}

void OnPhysicsProcess(Caller* instance, double delta)
{
	auto* org = GetSelf<CharacterBody2D>(instance);
	if (!org) return;
	auto& state = org_states[org];
	if (state.dead) return;

	auto* sprite = org->get_node<AnimatedSprite2D>("AnimatedSprite2D");
	auto* attack_box = org->get_node<Area2D>("AttackBox");
	auto* attack_shape = org->get_node<CollisionShape2D>("AttackBox/CollisionShape2D");

	if (state.attack_cooldown > 0.0) state.attack_cooldown -= delta;
	if (state.invulnerable_time > 0.0)
	{
		state.invulnerable_time -= delta;
		if (state.invulnerable_time <= 0.0)
		{
			state.invulnerable = false;
			if (sprite) sprite->set_modulate(Color(1, 1, 1, 1));
		}
	}
	if (state.attack_active_time > 0.0)
	{
		state.attack_active_time -= delta;
		if (state.attack_active_time <= 0.0)
			atur_hitbox_serang(attack_box, attack_shape, false);
	}

	// Satu player utama diambil langsung dari grup agar tidak menyalin daftar overlap setiap frame.
	CharacterBody2D* target = nullptr;
	double jarak_terdekat = 1.0e20;
	auto* area_deteksi = org->get_node<Area2D>("AreaDeteksi");
	SceneTree* tree = org->get_tree();
	Node* player_node = tree ? tree->get_first_node_in_group("player") : nullptr;
	if (player_node && player_node != org)
	{
		auto* calon = Object::cast_to<CharacterBody2D>(player_node);
		if (calon)
		{
			Variant status_mati = calon->get("sudah_mati_player");
			const bool player_mati = status_mati.get_type() == Variant::BOOL && static_cast<bool>(status_mati);
			const double jarak = org->get_global_position().distance_to(calon->get_global_position());
			const bool dalam_area = area_deteksi
				? area_deteksi->overlaps_body(calon)
				: jarak <= ORG_DETECTION_RADIUS;
			if (!player_mati && dalam_area)
			{
				target = calon;
				jarak_terdekat = jarak;
			}
		}
	}

	const bool player_terlihat = target != nullptr;
	const bool player_dekat = player_terlihat && jarak_terdekat <= ORG_ATTACK_RANGE;
	OrgState state_baru = tentukan_state_org(player_terlihat, player_dekat);
	state.ai_state = static_cast<int>(state_baru);

	if (!player_terlihat)
	{
		org->set_velocity(Vector2(0.0, 0.0));
		atur_hitbox_serang(attack_box, attack_shape, false);
		state.attack_active_time = 0.0;
		mainkan_animasi_idle(sprite);
	}
	else if (state_baru == OrgState::Walk)
	{
		Vector2 arah = target->get_global_position() - org->get_global_position();
		org->set_velocity(arah.normalized() * ORG_SPEED);
		if (sprite) sprite->set_flip_h(arah.x < 0.0);
		mainkan_animasi_idle(sprite);
	}
	else
	{
		org->set_velocity(Vector2(0.0, 0.0));
		mainkan_animasi_idle(sprite);

		// Serang sebentar setiap cooldown. Area serang milik scene dipakai di sini.
		if (state.attack_cooldown <= 0.0)
		{
			atur_hitbox_serang(attack_box, attack_shape, true);
			state.attack_active_time = ORG_ATTACK_ACTIVE_TIME;
			state.attack_cooldown = ORG_ATTACK_COOLDOWN;
		}
	}

	org->move_and_slide();

	// Periksa langsung AttackBox player, tanpa membuat daftar area overlap per frame.
	auto* hitbox = org->get_node<Area2D>("Hitbox");
	if (!hitbox || state.invulnerable) return;
	Node* penyerang = tree ? tree->get_first_node_in_group("player") : nullptr;
	if (!penyerang || penyerang == org || penyerang->is_in_group("musuh")) return;
	auto* player_attack = penyerang->get_node<Area2D>("AttackBox");
	if (!player_attack || (!player_attack->is_monitoring() && !player_attack->is_monitorable())) return;
	if (!hitbox->overlaps_area(player_attack)) return;

	int damage = 1;
	Variant damage_player = penyerang->get("damage_player");
	if (damage_player.get_type() == Variant::INT)
		damage = static_cast<int>(damage_player);

	state.health = MAX(0, state.health - MAX(1, damage));
	auto* bar_darah = org->get_node<TextureProgressBar>("darah");
	if (bar_darah)
	{
		bar_darah->set_value(state.health);
		bar_darah->show();
	}

	if (state.health <= 0)
	{
		state.dead = true;
		org->set_velocity(Vector2(0.0, 0.0));
		auto* attack_box = org->get_node<Area2D>("AttackBox");
w		auto* attack_shape = org->get_node<CollisionShape2D>("AttackBox/CollisionShape2D");
		auto* hit_shape = org->get_node<CollisionShape2D>("Hitbox/CollisionShape2D");
		atur_hitbox_serang(attack_box, attack_shape, false);
		if (hit_shape) hit_shape->set_deferred("disabled", true);
		org->set_physics_process(false);
		org->hide();
		return;
	}

	state.invulnerable = true;
	state.invulnerable_time = 0.5;
	if (sprite) sprite->set_modulate(Color(1.8, 0.4, 0.4, 1));
}

JENOVA_SCRIPT_END
