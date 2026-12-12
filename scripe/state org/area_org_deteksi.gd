extends Area2D

var org: CharacterBody2D


func _ready() -> void:
	org = get_parent() as CharacterBody2D
	if not body_entered.is_connected(_on_body_entered):
		body_entered.connect(_on_body_entered)
	if not body_exited.is_connected(_on_body_exited):
		body_exited.connect(_on_body_exited)


func _on_body_entered(body: Node2D) -> void:
	if org and body.is_in_group("player"):
		org.call("on_player_terdeteksi", body)


func _on_body_exited(body: Node2D) -> void:
	if org and body.is_in_group("player"):
		org.call("on_player_hilang", body)
