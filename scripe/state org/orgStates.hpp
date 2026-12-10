#pragma once

// Tiga kondisi utama yang bisa dimiliki AI org.
enum class OrgState : int
{
	Idle = 0,
	Walk = 1,
	Attack = 2
};

// Memilih keadaan berdasarkan apakah player terlihat dan sudah dekat.
inline OrgState tentukan_state_org(bool player_terlihat, bool player_dekat)
{
	if (!player_terlihat) return OrgState::Idle;
	if (player_dekat) return OrgState::Attack;
	return OrgState::Walk;
}
