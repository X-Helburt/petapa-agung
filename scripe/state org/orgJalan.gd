extends OrgAIState


func enter() -> void:
	org.call("mainkan_animasi_idle")


func exit() -> void:
	org.velocity = Vector2.ZERO


func physics_update(_delta: float) -> void:
	if not org.call("target_valid"):
		org.call("ubah_state", "idle")
		return

	var target := org.get("target_player") as CharacterBody2D
	var arah: Vector2 = target.global_position - org.global_position
	if arah.length() <= float(org.get("jarak_serang")):
		org.call("ubah_state", "serang")
		return

	org.velocity = arah.normalized() * float(org.get("kecepatan_org"))
	var animasi := org.get_node("AnimatedSprite2D") as AnimatedSprite2D
	animasi.flip_h = arah.x < 0.0
	org.call("mainkan_animasi_idle")
