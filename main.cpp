#include "Player.h"
#include "Monster.h"
#include "Item.h"
#include "AlchemyWorkshop.h"
#include <iostream>
#include <string>
#include <vector>
#include <cstdlib> // rand(), srand() 사용을 위해 추가
#include <ctime>   // time() 사용을 위해 추가

using namespace std;

// 컴파일러가 main을 읽을 때 void setPotion를 미리 알아야 함
static void setPotion(int count, int* p_hpPotion, int* p_mpPotion)
{
    *p_hpPotion = count;
    *p_mpPotion = count;
}
int main(void)
{
    srand(static_cast<unsigned int>(time(nullptr)));

    string name;
    int hp, mp, power, defence, choice;
    Player* player = nullptr; // Player 객체를 담을 변수 생성 → 아직 비어있음

    cout << "===========================================" << endl;
    cout << "         [ 던전 탈출 텍스트 RPG ]" << endl;
    cout << "===========================================" << endl;
    cout << endl;
    cout << "당신의 이름을 입력해주세요: ";
    getline(cin, name);
    cout << endl;
    
    while (true) 
    {
        cout << "============================================\n";
        cout << "* [스탯 설정] [모든 스탯은 40 ~ 50 사이로 적어주세요]" << endl;
        cout << "* 하드하게 즐기고 싶다면 모든 스탯 40 추천" << endl;
        cout << "============================================\n";
        cout << endl;
        cout << "* [HP][MP][공격력][방어력]" << endl;

        if (!(cin >> hp >> mp >> power >> defence)) 
        {
            cout << "* 숫자만 입력해주세요." << endl;
            cin.clear();
            cin.ignore(100, '\n');
            continue;
        }
        if (   
            (40 <= hp && hp <= 50) 
         && (40 <= mp && mp <= 50)
         && (40 <= power && power <= 50)
         && (40 <= defence && defence <= 50)
           )
        {
            break;
        }
        cout << "* 모든 스탯은 40 ~ 50 사이여야 합니다." << endl;
    }
    cout << endl; 
   
    bool isPowerUpgrade = false;
    bool isDefenceUpgrade = false;
    bool isGameStart = false;
    int hpPotion = 0;
    int mpPotion = 0;

    setPotion(5, &hpPotion, &mpPotion);

    cout << "* [HP물약] " << hpPotion << "개, [MP물약] " << mpPotion << "개가 기본 지급되었습니다." << endl;

    while (!isGameStart) 
    {
        cout << "============================================\n";
        cout << "             < 캐릭터 강화 >\n";
        cout << "[1.HP 회복] [2.MP 회복]\n";
        cout << "[3.공격력 증가] [4.방어력 증가]\n";
        cout << "[5.현재 능력치 확인] [0.게임 시작]\n";
        cout << "============================================\n";
        cout << "* 번호를 선택해주세요: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            if (hpPotion > 0)
            {
                hp += 20;
                hpPotion--;
                cout << "* [HP 20 회복] (남은 HP 물약: " << hpPotion << "개)\n";
            }
            else
                cout << "* [HP물약 부족]\n";
            break;

        case 2:
            if (mpPotion > 0)
            {
                mp += 20;
                mpPotion--;
                cout << "* [MP 20 회복] (남은 MP 물약: " << mpPotion << "개)\n";
            }
            else
                cout << "* [MP 물약 부족]\n";
            break;

        case 3:
            if (!isPowerUpgrade)
            {
                power += 10;
                isPowerUpgrade = true;
                cout << "* [공격력]이 10 증가하였습니다.\n";
            }
            else
            {
                cout << "* [공격력 증가]는 이미 적용되었습니다.\n";
            }
            break;

        case 4:
            if (!isDefenceUpgrade)
            {
                defence += 10;
                isDefenceUpgrade = true;
                cout << "* [방어력]이 10 증가하였습니다.\n";
            }
            else
            {
                cout << "* [방어력 증가]는 이미 적용되었습니다.\n";
            }
            break;

        case 5:
            cout << "============================================\n";
            cout << "* [현재 능력치 확인]\n";
            cout << "* [HP] " << hp << " | [MP] " << mp << endl;
            cout << "* [공격력] " << power << " | [방어력] " << defence << endl;
            break;

        case 0:
            isGameStart = true;
            break;

        default:
            cout << "* 잘못된 입력입니다.\n";
            break;
        }
    }

    while (true)
    {
        cout << endl;
        cout << "============================================\n";
        cout << "             < 전직 시스템 >\n";
        cout << "[원하는 직업 중 하나를 골라 전직해주세요]\n";
        cout << "============================================\n";
        cout << "[1.전사] [2.궁수] [3.마법사] [4.도적]" << endl;
        cout << "* [선택]: ";

        if (!(cin >> choice))
        {
            cout << "숫자만 입력해주세요." << endl;
            cin.clear();
            cin.ignore(100, '\n');
            continue;
        }

        bool isSuccess = true;

        switch (choice)
        {
        case 1:
            player = new Warrior(name, hp, mp, power, defence);
            cout << "============================================\n";
            cout << "* [전사] 로 전직하였습니다." << endl;
            cout << "* [HP +20] [방어력 +20] [MP -10] " << endl;
            break;

        case 2:
            player = new Archer(name, hp, mp, power, defence);
            cout << "============================================\n";
            cout << "* [궁수] 로 전직하였습니다." << endl;
            cout << "* [HP +20] [공격력 +20] [방어력 -10]" << endl;
            break;

        case 3:
            player = new Magician(name, hp, mp, power, defence);
            cout << "============================================\n";
            cout << "* [마법사] 로 전직하였습니다." << endl;
            cout << "* [MP +30] [공격력 +10] [HP -10] " << endl;
            break;

        case 4:
            player = new Thief(name, hp, mp, power, defence);
            cout << "============================================\n";
            cout << "* [도적] 으로 전직하였습니다." << endl;
            cout << "* [MP +10] [공격력 +30] [방어력 -10]" << endl;
            break;

        default:
            cout << "============================================\n";
            cout << "* 잘못된 입력입니다." << endl;
            isSuccess = false; // 잘못 입력 시에도 루프를 탈출하지 못하도록 막음
            break;
        }

        if (isSuccess) break; // 이제 올바른 번호를 선택했을 때만 탈출
    }
    cout << endl;
    player->attack();

    cout << endl;
    player->printPlayerStatus();

    vector<Item> inventory; // 아이템을 저장할 가방 (루프 밖에 있어야 안 사라짐)
    bool isGameOver = false;

    while (!isGameOver)
    {      
        cout << "             < 메인 메뉴 >\n";
        cout << "1. 동굴 입장 [슬라임 출몰 지역]" << endl;
        cout << "2. 숲 입장 [고블린 출몰 지역]" << endl;
        cout << "3. 인벤토리 확인" << endl;
        cout << "4. 포션 제작소" << endl;
        cout << "0. 게임 종료" << endl;
        cout << endl;

        cout << "* 선택: ";
        cin >> choice;

        switch (choice)
        {
        case 1: // 1. 동굴 입장
        case 2: // 2. 숲 입장
        {
            Monster* enemy = nullptr;

            if (choice == 1)
            {
                cout << "* 동굴에서 슬라임이 나타났습니다." << endl;
                enemy = new Monster("슬라임", 70, 30, 20, "맑은 물", 30, 30);
            }
            else
            {
                cout << "* 숲에서 고블린이 나타났습니다." << endl;
                enemy = new Monster("고블린", 80, 50, 10, "허브", 30, 40);
            }

            bool isEscaped = false;

            while (player->getHP() > 0 && enemy->getHP() > 0) // 전투 루프
            {
                cout << "\n============================================\n";
                cout << "[" << enemy->getName() << "]"
                     << "* HP: " << enemy->getHP() 
                     << " | 공격력: " << enemy->getPower()
                     << " | 방어력: " << enemy->getDefence() << "]" << endl;
                cout << "[" << player->getName() << "]"
                     << "* HP: " << player->getHP()
                     << " | MP: " << player->getMP()
                     << " | 공격력: " << player->getPower()
                     << " | 방어력: " << player->getDefence() << "]" << endl;
                cout << "============================================\n";
                cout << "* [1.공격] [2.방어] [3.도주]\n";
                cout << "* 행동을 선택하세요: ";

                int battleChoice;
                if (!(cin >> battleChoice))
                {
                    cout << "* 숫자만 입력해주세요." << endl;
                    cin.clear();
                    cin.ignore(100, '\n');
                    continue;
                }
                cout << "\n============================================\n";
                // 1.공격
                if (battleChoice == 1) 
                {   
                    int damageToMonster = player->getPower() - enemy->getDefence();                    
                    if (damageToMonster <= 0) damageToMonster = 1; 

                    enemy->setHP(enemy->getHP() - damageToMonster);
                    cout << player->getName() << "의 공격! " << damageToMonster << "의 데미지!" << endl;
                    // 몬스터가 죽으면 즉시 중단
                    if (enemy->getHP() <= 0) break; 
                    enemy->attack(player, 0);
                }
                // 2.방어
                else if (battleChoice == 2) 
                {
                    cout << player->getName() << "이(가) 방어 자세를 취합니다." << endl;
                    enemy->attack(player, 10);
                }
                // 3.도주
                else if (battleChoice == 3) 
                {         
                    if (rand() % 2 == 0) // 50% 확률로 도주 성공 
                    {
                        cout << "* 성공적으로 도망쳤습니다." << endl;
                        isEscaped = true;
                        break;
                    }
                    else
                    {
                        cout << "* 도망에 실패했습니다... 몬스터가 공격합니다!" << endl;                                               
                        enemy->attack(player, -10);
                    }
                }
                else
                {
                    cout << "* 잘못된 입력입니다." << endl;
                }
            } // 전투 루프 종료

                if (player->getHP() > 0 && enemy->getHP() <= 0)
                {
                    cout << "* [전투 승리]" << endl;
                    if (inventory.size() < 10)
                    {
                        player->gainExp(enemy->getExpReward()); // 경험치 지급

                        Item droppedItem = { enemy->getDropItemName(), 30 };
                        inventory.push_back(droppedItem);
                        cout << "-> " << droppedItem.name << "을(를) 획득했습니다." << endl;
cout                                  << "============================================\n";
                    }
                    else
                    {
                        cout << "* 인벤토리가 가득 차서 아이템을 보관할 수 없습니다. [최대 10개]" << endl;
                        cout << "============================================\n";
                    }
                }
                else if (isEscaped == true)
                {                    
                    cout << "* [전투 중단] 무사히 탈출했습니다." << endl;
                    cout << "============================================\n";
                }
                else
                {
                    cout << "* [전투 패배...]" << player->getName() << "이(가) 쓰러졌습니다." << endl;
                    cout << "============================================\n";
                }

                delete enemy; // 메모리 해제
                break;
                                     
        } // case 1 , case 2 종료            

        case 3:  // 3. 인벤토리 확인
        {
            cout << "* [ 인벤토리 (" << inventory.size() << "/10) ]" << endl;
            if (inventory.empty())
            {
                cout << "* 비어 있습니다." << endl;
                cout << "============================================\n";
            }
            else
            {
                for (int i = 0; i < inventory.size(); ++i)
                {
                    cout << i + 1 << ". ";
                    inventory[i].PrintInfo(); // Item.h에 만든 출력 함수
                    cout << endl;
                }
            }
            break;
        } // case 2 종료

        case 4: // 4. 포션 제작소
        {
            AlchemyWorkshop workshop;

            workshop.OpenPotionShop();
            break;
        }

        case 0: // 0번 선택 시 while문 탈출 
        {
            cout << "* 게임을 종료합니다." << endl;
            isGameOver = true;
            break;
        }

        default:
        {
            cout << "* 잘못된 입력입니다." << endl;
            break;
        }
        } // switch (choice) 종료

    } // while (!isGameOver) 종료

    delete player;
    return 0;
} // int main(void) 함수 종료