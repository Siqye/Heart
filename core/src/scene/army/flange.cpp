#include "flange.hpp"
#include <algorithm>
#include <cstddef>

namespace heartCore {
	namespace {
		float closeCombatMultiplier(CloseCombatDamageType type) {
			switch (type) {
			case CloseCombatDamageType::SWORD: return 1.0f;
			case CloseCombatDamageType::SPEAR: return 1.1f;
			case CloseCombatDamageType::PIKE: return 1.15f;
			case CloseCombatDamageType::ARQUEBUS: return 1.2f;
			}
			return 1.0f;
		}

		float rangeCombatMultiplier(RangeCombatDamageType type) {
			switch (type) {
			case RangeCombatDamageType::BOW: return 1.0f;
			case RangeCombatDamageType::CROSSBOW: return 1.15f;
			case RangeCombatDamageType::ARQUEBUS: return 1.2f;
			case RangeCombatDamageType::SLING: return 0.9f;
			}
			return 1.0f;
		}

		float typeMultiplier(UnitType attacker, UnitType defender) {
			if ((attacker == UnitType::CAVALRY && defender == UnitType::INFANTRY) ||
				(attacker == UnitType::INFANTRY && defender == UnitType::ARTILLERY) ||
				(attacker == UnitType::ARTILLERY && defender == UnitType::CAVALRY))
				return 1.1f;
			return 1.0f;
		}

		float damageFor(const Unit& attacker, const Unit& defender) {
			const bool ranged = std::to_integer<unsigned int>(attacker.range) > 0;
			const float baseAttack = static_cast<float>(std::to_integer<unsigned int>(
				ranged ? attacker.rangeAttack : attacker.meleeAttack));
			const float morale = std::clamp(attacker.m_morale, 0.0f, 100.0f);
			const float width = static_cast<float>(std::to_integer<unsigned int>(attacker.combatWidth));
			const float armor = static_cast<float>(std::to_integer<unsigned int>(defender.armor));
			const float meleeDefence = static_cast<float>(std::to_integer<unsigned int>(defender.meleeDefence));

			float damage = baseAttack * (0.5f + morale / 100.0f) * (1.0f + width / 100.0f);
			damage *= ranged ? rangeCombatMultiplier(attacker.rcType) : closeCombatMultiplier(attacker.ccType);
			damage *= typeMultiplier(attacker.uType, defender.uType);
			if (ranged) {
				const float range = static_cast<float>(std::to_integer<unsigned int>(attacker.range));
				damage *= 1.0f + range / 100.0f;
				if (attacker.sType == ShellType::DART)
					damage *= 1.1f;
			}

			// Armor and melee defence both reduce incoming damage; at least one point gets through.
			return std::max(1.0f, damage * 100.0f / (100.0f + armor + meleeDefence));
		}
	}

	Flange::Flange()
		: m_left(nullptr), m_right(nullptr), m_mode(FlangeMode::BALANCE)
	{}

	Flange::Flange(Flange* left, Flange* right) 
		: m_left(left), m_right(right), m_mode(FlangeMode::BALANCE)
	{}

	void Flange::battle(Flange* attack, Flange* defence) {
		if (!attack || !defence || attack == defence)
			return;

		const std::size_t pairCount = std::min(attack->units.size(), defence->units.size());
		std::vector<float> attackDamage(pairCount, 0.0f);
		std::vector<float> defenceDamage(pairCount, 0.0f);

		// Calculate both sides before applying damage so each pair gets to retaliate.
		for (std::size_t i = 0; i < pairCount; ++i) {
			const Unit* attacker = attack->units[i];
			const Unit* defender = defence->units[i];
			if (!attacker || !defender || attacker == defender)
				continue;
			attackDamage[i] = damageFor(*attacker, *defender);
			defenceDamage[i] = damageFor(*defender, *attacker);
		}

		for (std::size_t i = 0; i < pairCount; ++i) {
			Unit* attacker = attack->units[i];
			Unit* defender = defence->units[i];
			if (!attacker || !defender || attacker == defender)
				continue;

			attacker->health -= defenceDamage[i];
			defender->health -= attackDamage[i];
			attacker->m_morale = std::max(0.0f, attacker->m_morale - defenceDamage[i] * 0.1f);
			defender->m_morale = std::max(0.0f, defender->m_morale - attackDamage[i] * 0.1f);
		}

		std::erase_if(attack->units, [](const Unit* unit) { return !unit || unit->health <= 0.0f; });
		std::erase_if(defence->units, [](const Unit* unit) { return !unit || unit->health <= 0.0f; });
	}
}

