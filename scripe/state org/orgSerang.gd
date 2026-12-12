extends OrgAIState


func enter() -> void:
	org.velocity = Vector2.ZERO
	org.call("mainkan_animasi_idle")
	org.call("mulai_serangan")


func physics_update(_delta: float) -> void:
	if not org.call("target_valid"):
		org.call("ubah_state", "idle")
		return

	var target := org.get("target_player") as CharacterBody2D
	var jarak: float = org.global_position.distance_to(target.global_position)
	if jarak > float(org.get("jarak_serang")):
		org.call("ubah_state", "jalan")
		return

	org.velocity = Vector2.ZERO
	if float(org.get("cooldown_serang")) <= 0.0:
		org.call("mulai_serangan")
	org.call("mainkan_animasi_idle")
