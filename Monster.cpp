#include "Monster.h"
#include "Player.h" // Player 의 getter 를 써야됨
#include <iostream>
// 생성자 선언
Monster::Monster(std::string name, int hp, int power, int defence, 
			     std::string dropItemName, int dropItemPrice, int expReward)
	// 초기화 리스트
	: name(name), hp(hp), power(power), defence(defence), 
	dropItemName(dropItemName), dropItemPrice(dropItemPrice), expReward(expReward)
{
}
// getter, setter
int Monster::getHP() const { return hp; } 
// this->hp 매개변수 이름과 멤버변수 이름 구분해야됨
void Monster::setHP(int hp) { this->hp = hp; } 
int Monster::getPower() const { return power; }
int Monster::getDefence() const { return defence; }
std::string Monster::getName() const { return name; }
std::string Monster::getDropItemName() const { return dropItemName; }
int Monster::getExpReward() const { return expReward; } // 경험치

// Monster의 공격 함수 구현			 
void Monster::attack(Player* player, int defenseBonus) 
{	// 기본 방어력 + 현재 상황에 따른 +방어력
	int finalPlayerDefence = player->getDefence() + defenseBonus;
	
	int damageToPlayer = this->power - finalPlayerDefence;
	if (damageToPlayer <= 0) 
	{
		damageToPlayer = 1; // // 최소 데미지 보정
	}

	player->setHP(player->getHP() - damageToPlayer);

	std::cout << name << "이(가) " << player->getName() 
					  << "을(를) 공격!" << std::endl;	
}

