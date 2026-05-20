#pragma once

#include <iostream>
#include <string>

class Player
{
protected:

	std::string name;
	std::string job;	
	int hp;
	int mp;
	int power;
	int defence;

	int level;
	int exp;
	int maxexp;

public:

	Player(std::string name, int hp, int mp, int power, int defence);
	
	virtual ~Player(); // 가상 소멸자

	std::string getName() const; // getter, setter
	std::string getJob() const;

	int getHP() const;
	int getMP() const;

	int getPower() const; // 추가
	int getDefence() const;
	
	void setHP(int HP); 
	void setMP(int MP);

	int getlevel() const;
	int getExp() const;
	int getmaxExp() const;

	void gainExp(int amount);
	void levelUp();
	
	void printPlayerStatus() const;

	virtual void attack() = 0; // 순수 가상함수
};

class Warrior : public Player // 전사
{
public:

	Warrior(std::string name, int hp, int mp, int power, int defence);
	void attack() override;
};

class Archer : public Player // 궁수
{
public:

	Archer(std::string name, int hp, int mp, int power, int defence);
	void attack() override;
};

class Magician : public Player // 마법사
{
public:

	Magician(std::string name, int hp, int mp, int power, int defence);
	void attack() override;
};

class Thief : public Player // 도적
{
public:

	Thief(std::string name, int hp, int mp, int power, int defence);
	void attack() override;
};

