#include "Player.h"

using namespace std;

Player::Player(string name, int hp, int mp, int power, int defence)                         
{
    this->name = name;
    this->hp = hp;
    this->mp = mp;
    this->power = power;
    this->defence = defence;
    
    this->level = 1;
    this->exp = 0;
    this->maxexp = 100;
}

Player::~Player()
{
}

void Player::printPlayerStatus() const
{
    cout << "============================================" << endl;
    cout << "닉네임: " << name
        << " | 직업: " << job
        << " | Lv. " << level << endl;
    cout << "HP: " << hp
        << " | MP: " << mp
        << " | 공격력: " << power
        << " | 방어력: " << defence << endl;
    cout << "============================================" << endl;
}

// getter, setter 
string Player::getName() const { return name; } 
string Player::getJob() const { return job; }

int Player::getHP() const { return hp; }
int Player::getMP() const { return mp; }

int Player::getPower() const { return power; }
int Player::getDefence() const { return defence; }

void Player::setHP(int HP) { this->hp = HP; }
void Player::setMP(int MP) { this->mp = MP; }

int Player::getlevel() const { return level; }
int Player::getExp() const { return exp; }
int Player::getmaxExp() const { return maxexp; }

// 레벨업 
void Player::gainExp(int amount)
{
    exp += amount;
    cout << "-> 경험치 +" << amount << " 획득! (현재 경험치: " << exp << "/" << maxexp << ")" << endl;

    // exp >= maxExp이면 레벨업 처리
    while (exp >= maxexp)
    {
        levelUp();
    }
}

void Player::levelUp() 
{
    cout << "\n... 레벨업 조건 충족" << endl;

    level++;              // 레벨 증가
    exp -= maxexp;        // 경험치 이월 처리 
    maxexp += 50;         // 다음 레벨에 필요한 최대 경험치 증가

    // 스탯 증가
    hp += 10;
    mp += 5;
    power += 5;

    cout << "-> 레벨 업! Lv." << level - 1 << " -> Lv." << level << endl;
    cout << "-> HP +10, MP +5, 공격력 +5 증가!" << endl;
}

//전사
Warrior::Warrior(string name, int hp, int mp, int power, int defence)
    : Player(name, hp, mp, power, defence)
{
    job = "전사";
    this->hp += 20;
    this->defence += 20;
    this->mp -= 10;
}

void Warrior::attack()
{
    cout << "[강타] 스킬 획득" << endl;
}

// 궁수
Archer::Archer(string name, int hp, int mp, int power, int defence)
    : Player(name, hp, mp, power, defence)
{
    job = "궁수";
    this->hp += 20;
    this->power += 20;   
    this->defence -= 10;
}

void Archer::attack()
{
    cout << "* 멀티샷 스킬 획득!" << endl;
}

// 마법사
Magician::Magician(string name, int hp, int mp, int power, int defence)
    : Player(name, hp, mp, power, defence)
{
    job = "마법사";
    this->mp += 30;
    this->power += 10;
    this->hp -= 10;
}

void Magician::attack()
{
    cout << "* 파이어볼 스킬 획득!" << endl;
}

// 도적
Thief::Thief(string name, int hp, int mp, int power, int defence)
    : Player(name, hp, mp, power, defence)
{
    job = "도적";
    this->mp += 10;
    this->power += 30;
    this->defence -= 10;
}

void Thief::attack()
{
    cout << "기습 스킬 획득!" << endl;
}

