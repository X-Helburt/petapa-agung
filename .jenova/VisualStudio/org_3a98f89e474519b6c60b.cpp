// Jenova Preprocessor Definitions
#define JENOVA_VERSION "0.3.9.9"
#define JENOVA_COMPILER "Microsoft Visual C++ Compiler"
#define MSVC_COMPILER
#define JENOVA_CUSTOM

#line 1 "C:/Users/SHOFIY SALSABILA/OneDrive/Desktop/godot/Petapa agung/scripe/org.cpp"
/* Jenova C++ Node Base Script (Meteora) */

#include <Godot/godot.hpp>
#include <Godot/classes/character_body2d.hpp>
#include <Godot/classes/animated_sprite2d.hpp>
#include <Godot/classes/area2d.hpp>
#include <Godot/classes/collision_shape2d.hpp>
#include <Godot/classes/node.hpp>
#include <Godot/classes/scene_tree.hpp>
#include <Godot/classes/texture_progress_bar.hpp>
#include <Godot/variant/variant.hpp>
#include <algorithm>
#include <unordered_map>

#include "scripe/state org/orgStates.hpp"
#include "scripe/state org/orgIdle.hpp"

struct OrgRuntimeState
{
	int health = 30;
	int damage = 5;
	bool invulnerable = false;
	bool dead = false;
	bool state_initialized = false;
	double invulnerable_time = 0.0;
	double attack_cooldown = 0.0;
	double attack_active_time = 0.0;
	OrgState current_state = OrgState::Idle;
};

constexpr double ORG_SPEED = 154.78;
constexpr double ORG_ATTACK_RANGE = 28.0;
constexpr double ORG_ATTACK_COOLDOWN = 0.9;
constexpr double ORG_ATTACK_ACTIVE_TIME = 0.18;
constexpr int ORG_MAX_HEALTH = 30;
constexpr double ORG_DETECTION_RADIUS = 171.29214;

std::unordered_map<godot::CharacterBody2D*, OrgRuntimeState> org_states;

void atur_hitbox_serang(godot::Area2D* area, godot::CollisionShape2D* shape, bool aktif)
{
	if (area)
	{
		area->set_deferred("monitoring", aktif);
		area->set_deferred("monitorable", aktif);
	}
	if (shape) shape->set_deferred("disabled", !aktif);
}

void set_attack_box(godot::CharacterBody2D* org, bool aktif)
{
	if (!org) return;
	atur_hitbox_serang(
		org->get_node<godot::Area2D>("AttackBox"),
		org->get_node<godot::CollisionShape2D>("AttackBox/CollisionShape2D"),
		aktif);
}

void atur_hud_darah(godot::CharacterBody2D* org, int darah, bool terlihat)
{
	auto* bar_darah = org ? org->get_node<godot::TextureProgressBar>("darah") : nullptr;
	if (!bar_darah) return;
	bar_darah->set_value(darah);
	if (terlihat) bar_darah->show();
}

void mainkan_animasi_idle(godot::CharacterBody2D* org)
{
	auto* sprite = org ? org->get_node<godot::AnimatedSprite2D>("AnimatedSprite2D") : nullptr;
	if (sprite && sprite->get_animation() != godot::StringName("idle org"))
		sprite->play("idle org");
}

void masuk_state_org(godot::CharacterBody2D* org, OrgRuntimeState& runtime, OrgState state)
{
	if (!org) return;
	switch (state)
	{
		case OrgState::Idle:
			org->set_velocity(godot::Vector2(0.0, 0.0));
			set_attack_box(org, false);
			mainkan_animasi_idle(org);
			break;
		case OrgState::Walk:
			set_attack_box(org, false);
			mainkan_animasi_idle(org);
			break;
		case OrgState::Attack:
			org->set_velocity(godot::Vector2(0.0, 0.0));
			mainkan_animasi_idle(org);
			break;
		case OrgState::Dead:
			runtime.dead = true;
			org->set_velocity(godot::Vector2(0.0, 0.0));
			set_attack_box(org, false);
			if (auto* hit_shape = org->get_node<godot::CollisionShape2D>("Hitbox/CollisionShape2D"))
				hit_shape->set_deferred("disabled", true);
			org->set_physics_process(false);
			org->hide();
			break;
	}
}

void keluar_state_org(godot::CharacterBody2D* org, OrgState state)
{
	if (!org) return;
	if (state == OrgState::Attack) set_attack_box(org, false);
	if (state == OrgState::Walk || state == OrgState::Attack)
		org->set_velocity(godot::Vector2(0.0, 0.0));
}

void ubah_state_org(godot::CharacterBody2D* org, OrgRuntimeState& runtime, OrgState state_baru)
{
	if (!org || (runtime.state_initialized && runtime.current_state == state_baru)) return;
	if (runtime.state_initialized) keluar_state_org(org, runtime.current_state);
	runtime.current_state = state_baru;
	runtime.state_initialized = true;
	masuk_state_org(org, runtime, state_baru);
}

void perbarui_state_org(godot::CharacterBody2D* org, OrgRuntimeState& runtime, double)
{
	if (!org) return;
	switch (runtime.current_state)
	{
		case OrgState::Idle:
			org->set_velocity(godot::Vector2(0.0, 0.0));
			break;
		case OrgState::Walk:
		{
			godot::SceneTree* tree = org->get_tree();
			godot::Node* player_node = tree ? tree->get_first_node_in_group("player") : nullptr;
			auto* player = godot::Object::cast_to<godot::CharacterBody2D>(player_node);
			if (!player)
			{
				org->set_velocity(godot::Vector2(0.0, 0.0));
				break;
			}

			godot::Vector2 arah = player->get_global_position() - org->get_global_position();
			org->set_velocity(arah.normalized() * ORG_SPEED);
			auto* sprite = org->get_node<godot::AnimatedSprite2D>("AnimatedSprite2D");
			if (sprite) sprite->set_flip_h(arah.x < 0.0);
			mainkan_animasi_idle(org);
			break;
		}
		case OrgState::Attack:
			org->set_velocity(godot::Vector2(0.0, 0.0));
			mainkan_animasi_idle(org);
			if (runtime.attack_cooldown <= 0.0)
			{
				set_attack_box(org, true);
				runtime.attack_active_time = ORG_ATTACK_ACTIVE_TIME;
				runtime.attack_cooldown = ORG_ATTACK_COOLDOWN;
			}
			break;
		case OrgState::Dead:
			break;
	}
}

namespace JNV_3a98f89e474519b6c60b{

void _ready(jenova::sdk::Caller* instance)
{
	auto* org = jenova::sdk::GetSelf<godot::CharacterBody2D>(instance);
	if (!org) return;
	auto& runtime = org_states[org];
	runtime = OrgRuntimeState{};
	runtime.health = ORG_MAX_HEALTH;
	runtime.damage = 5;
	org->set_meta("damage_musuh", runtime.damage);
	atur_hud_darah(org, runtime.health, false);
	set_attack_box(org, false);
	ubah_state_org(org, runtime, ORG_IDLE_STATE);
}

void _exit_tree(jenova::sdk::Caller* instance)
{
	auto* org = jenova::sdk::GetSelf<godot::CharacterBody2D>(instance);
	if (org) org_states.erase(org);
}

void _physics_process(jenova::sdk::Caller* instance, double delta)
{
	auto* org = jenova::sdk::GetSelf<godot::CharacterBody2D>(instance);
	if (!org) return;
	auto state_it = org_states.find(org);
	if (state_it == org_states.end()) return;
	auto& runtime = state_it->second;
	if (runtime.dead) return;

	if (runtime.attack_cooldown > 0.0) runtime.attack_cooldown -= delta;
	if (runtime.invulnerable_time > 0.0)
	{
		runtime.invulnerable_time -= delta;
		if (runtime.invulnerable_time <= 0.0)
		{
			runtime.invulnerable = false;
			auto* sprite = org->get_node<godot::AnimatedSprite2D>("AnimatedSprite2D");
			if (sprite) sprite->set_modulate(godot::Color(1, 1, 1, 1));
		}
	}
	if (runtime.attack_active_time > 0.0)
	{
		runtime.attack_active_time -= delta;
		if (runtime.attack_active_time <= 0.0) set_attack_box(org, false);
	}

	godot::Node* player_node = org->get_tree()
		? org->get_tree()->get_first_node_in_group("player")
		: nullptr;
	auto* player = godot::Object::cast_to<godot::CharacterBody2D>(player_node);
	bool player_terlihat = false;
	bool player_dekat = false;
	if (player && player != org)
	{
		godot::Variant status_mati = player->get("sudah_mati_player");
		const bool player_mati = status_mati.get_type() == godot::Variant::BOOL && static_cast<bool>(status_mati);
		const double jarak = org->get_global_position().distance_to(player->get_global_position());
		auto* area_deteksi = org->get_node<godot::Area2D>("AreaDeteksi");
		const bool dalam_area = area_deteksi
			? area_deteksi->overlaps_body(player)
			: jarak <= ORG_DETECTION_RADIUS;
		player_terlihat = !player_mati && dalam_area;
		player_dekat = player_terlihat && jarak <= ORG_ATTACK_RANGE;
	}

	OrgState state_baru = tentukan_state_org(player_terlihat, player_dekat);
	ubah_state_org(org, runtime, state_baru);
	perbarui_state_org(org, runtime, delta);
	org->move_and_slide();

	auto* hitbox = org->get_node<godot::Area2D>("Hitbox");
	if (!hitbox || runtime.invulnerable || !player_terlihat || !player) return;
	auto* player_attack = player->get_node<godot::Area2D>("AttackBox");
	if (!player_attack || !player_attack->is_monitoring() || !hitbox->overlaps_area(player_attack)) return;

	int damage = 1;
	godot::Variant damage_player = player->get("damage_player");
	if (damage_player.get_type() == godot::Variant::INT)
		damage = static_cast<int>(damage_player);
	runtime.health = (std::max)(0, runtime.health - (std::max)(1, damage));
	atur_hud_darah(org, runtime.health, true);
	if (runtime.health <= 0)
	{
		ubah_state_org(org, runtime, OrgState::Dead);
		return;
	}

	runtime.invulnerable = true;
	runtime.invulnerable_time = 0.5;
	auto* sprite = org->get_node<godot::AnimatedSprite2D>("AnimatedSprite2D");
	if (sprite) sprite->set_modulate(godot::Color(1.8, 0.4, 0.4, 1));
}

}; using namespace JNV_3a98f89e474519b6c60b;
