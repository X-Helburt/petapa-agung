extends OrgAIState


func enter() -> void:
	org.velocity = Vector2.ZERO
	org.call("mainkan_animasi_idle")


func physics_update(_delta: float) -> void:
	if org.call("target_valid"):
		org.call("ubah_state", "jalan")
