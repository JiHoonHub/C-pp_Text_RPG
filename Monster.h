#pragma once

#include "Item.h"
#include <iostream>
#include <string>

class Player; // 전방 선언 (Player 객체 생성X , Player* 로 참조 / 순환 참조 오류 방지)
 
class Monster
{
private:

	std::string name;
	int hp;
	int power;
	int defence;
	std::string dropItemName;
	int dropItemPrice;
	int expReward; // 경험치

public:
	
	Monster(std::string name, int hp, int power, int defence, 
			std::string dropItem, int dropItemprice, int expReward);
		 
	int getHP() const; // getter, setter 
	void setHP(int hp);

	int getPower() const;
	int getDefence() const;

	std::string getName() const;
	std::string getDropItemName() const;
	int getExpReward() const; // 경험치 getter
	
	void attack(Player* player, int defenseBonus); // 공격
};
