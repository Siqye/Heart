#pragma once
#include <vector>



namespace heartCore {
	enum class UnitType {
		INFANTRY,
		CAVALRY,
		ARTILLERY
	};

	enum class CloseCombatDamageType {
		SWORD,
		SPEAR,
		PIKE,
		ARQUEBUS
	};

	enum class RangeCombatDamageType {
		BOW,
		CROSSBOW,
		ARQUEBUS,
		SLING
	};

	enum class ShellType : int {
		NO_SHELL = 0, // TYPE = DAMAGE
		DART = 10, 
	};
	
	struct Unit {
		UnitType uType;
		float m_morale;
		std::byte range;
		std::byte meleeAttack;
		std::byte rangeAttack;
		std::byte combatWidth;
		std::byte meleeDefence;
		std::byte armor;
		ShellType sType = ShellType::NO_SHELL; 
		CloseCombatDamageType ccType;
		RangeCombatDamageType rcType; 
	};

	enum class FlangeMode {
		DEFENCE,
		BALANCE,
		ATTACK
	};

	class Flange {
	private:
		Flange* m_right;
		FlangeMode m_mode;
		std::vector<Unit*> units;
		Flange* m_left;

	public:
		Flange();
		//Flange(Flange* left);
		//Flange(Flange* right);
		Flange(Flange* left, Flange* right);
		
		Flange(const Flange&) = delete;
		Flange(Flange&&) = delete;

		~Flange() = default;

		static void battle(Flange* attack, Flange* defence);

		//bool operator==(const Flange& right, const Flange& left) {
		//	return right.m_right == left.m_right || right.m_left == left.m_left;
		//}
	};
}