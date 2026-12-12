extends CharacterBody2D

const MAX_DARAH: int = 30
const WAKTU_SERANG: float = 0.18
const JEDA_SERANG: float = 0.9

@export var kecepatan_org: float = 154.78
@export var jarak_serang: float = 28.0

@onready var sprite: AnimatedSprite2D = $AnimatedSprite2D
@onready var hitbox: Area2D = $Hitbox
@onready var hit_shape: CollisionShape2D = $Hitbox/CollisionShape2D
@onready var attack_box: Area2D = $AttackBox
@onready var attack_shape: CollisionShape2D = $AttackBox/CollisionShape2D
@onready var area_deteksi: Area2D = $AreaDeteksi
@onready var darah_bar: TextureProgressBar = $darah

var state: OrgAIState
var states: Dictionary = {}
var target_player: CharacterBody2D = null
var darah: int = MAX_DARAH
var damage_musuh: int = 5
var sudah_mati: bool = false
var kebal: bool = false
var waktu_serang_aktif: float = 0.0
var cooldown_serang: float = 0.0


func _ready() -> void:
	darah_bar.max_value = MAX_DARAH
	darah_bar.value = darah
	darah_bar.hide()
	set_attack_box_active(false)
	if not hitbox.area_entered.is_connected(kena_serang):
		hitbox.area_entered.connect(kena_serang)

	states["idle"] = preload("res://scripe/state org/orgIdle.gd").new()
	states["jalan"] = preload("res://scripe/state org/orgJalan.gd").new()
	states["serang"] = preload("res://scripe/state org/orgSerang.gd").new()
	states["mati"] = preload("res://scripe/state org/orgMati.gd").new()
	for state_instance in states.values():
		state_instance.org = self
	ubah_state("idle")


func ubah_state(nama_state: String) -> void:
	if not states.has(nama_state):
		return
	if state:
		state.exit()
	state = states[nama_state]
	state.enter()


func _process(delta: float) -> void:
	if state:
		state.update(delta)


func _physics_process(delta: float) -> void:
	if cooldown_serang > 0.0:
		cooldown_serang = maxf(cooldown_serang - delta, 0.0)
	if waktu_serang_aktif > 0.0:
		waktu_serang_aktif = maxf(waktu_serang_aktif - delta, 0.0)
		if waktu_serang_aktif == 0.0:
			set_attack_box_active(false)

	if state:
		state.physics_update(delta)
	move_and_slide()


func on_player_terdeteksi(body: Node2D) -> void:
	if sudah_mati or not body.is_in_group("player"):
		return
	target_player = body as CharacterBody2D
	if target_player and state != states.get("serang"):
		ubah_state("jalan")


func on_player_hilang(body: Node2D) -> void:
	if target_player != body:
		return
	target_player = null
	if not sudah_mati and state != states.get("serang"):
		ubah_state("idle")


func target_valid() -> bool:
	return is_instance_valid(target_player) and not bool(target_player.get("sudah_mati_player"))


func mulai_serangan() -> void:
	if sudah_mati or cooldown_serang > 0.0:
		return
	set_attack_box_active(true)
	waktu_serang_aktif = WAKTU_SERANG
	cooldown_serang = JEDA_SERANG


func mainkan_animasi_idle() -> void:
	if sprite.animation != "idle org":
		sprite.play("idle org")


func set_attack_box_active(aktif: bool) -> void:
	attack_box.set_deferred("monitoring", aktif)
	attack_box.set_deferred("monitorable", aktif)
	attack_shape.set_deferred("disabled", not aktif)


func kena_serang(area: Area2D) -> void:
	if sudah_mati or kebal or area.name != "AttackBox":
		return
	var penyerang := area.get_parent()
	if penyerang == self or not penyerang.is_in_group("player"):
		return

	var damage_diterima: int = 1
	var damage_player: Variant = penyerang.get("damage_player")
	if damage_player != null:
		damage_diterima = int(damage_player)
	darah = maxi(darah - maxi(damage_diterima, 1), 0)
	darah_bar.value = darah
	darah_bar.show()
	if darah <= 0:
		ubah_state("mati")
		return

	kebal = true
	sprite.modulate = Color(1.8, 0.4, 0.4, 1.0)
	await get_tree().create_timer(0.5).timeout
	if not is_instance_valid(self):
		return
	kebal = false
	if not sudah_mati:
		sprite.modulate = Color.WHITE


func musuh_mati() -> void:
	sudah_mati = true
	target_player = null
	velocity = Vector2.ZERO
	waktu_serang_aktif = 0.0
	set_attack_box_active(false)
	hitbox.set_deferred("monitoring", false)
	area_deteksi.set_deferred("monitoring", false)
	hit_shape.set_deferred("disabled", true)
	darah_bar.hide()
	hide()
