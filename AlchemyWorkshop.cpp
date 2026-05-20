#include "AlchemyWorkshop.h"
#include <iostream>

using namespace std;

// 생성자 객체 생성할 때 자동 실행 초기화
AlchemyWorkshop::AlchemyWorkshop()
{
	// 포션 레시피
	recipes.push_back({ "HP 포션", "허브", "맑은 물" });
	recipes.push_back({ "MP 포션", "허브", "맑은 물" });
}
// 보관 중인 모든 조합법을 화면에 출력
void AlchemyWorkshop::ShowAllRecipes()
{
	cout << "[ 전체 레시피 ]" << endl;
	// recipes 벡터를 처음부터 끝까지 돌아서 다 꺼내기
	for (const auto& recipe : recipes) 
	{
		cout << "-> " << recipe.name << ": " << recipe.ingredient1 << " x1, " << recipe.ingredient2 << " x1" << endl;
	}
}
// 특정 단어가 포함된 이름의 포션 찾기
void AlchemyWorkshop::SearchByName(string name)
{
	bool found = false; // // 찾았는지 여부
	for (const PotionRecipe recipe : recipes)
	{
		// 포션 이름 안에 찾으려는 이름이 들어있는지 확인
		if (recipe.name.find(name) != string::npos) // npos == No Position
		{
			cout << "-> " << recipe.name << ": " << recipe.ingredient1 << " x1, " << recipe.ingredient2 << " x1" << endl;
			found = true; // 하나라도 찾으면 true로 변경
		}

	}
	if (!found) cout << "찾을 수 없습니다." << endl;
}
// 특정 재료가 들어가는 모든 포션 찾기
void AlchemyWorkshop::SearchByIngredient(string ingredient)

{	// 검색 조건에 맞는 레시피가 총 몇 개인지 세기 위한 변수. 0부터 시작
	int count = 0; 
	for (const PotionRecipe recipe : recipes)
	{
		// 첫 번째 재료 혹은 두 번째 재료 중 하나라도 일치하는 확인
		if (recipe.ingredient1.find(ingredient) != string::npos || recipe.ingredient2.find(ingredient) != string::npos) 
		{
			cout << "-> " << recipe.name << " (" << recipe.ingredient1 << " x1, " << recipe.ingredient2 << " x1)" << endl;
			count++; // 찾을 때마다 숫자 1씩 증가
		}
	}
	// 검색 결과가 1개 이상 있을 때만 총 개수 출력
	if (count > 0) cout << "총 " << count << "개의 레시피를 찾았습니다." << endl;
	
	else cout << "찾을 수 없습니다." << endl;
}
// 사용자의 입력을 받아 실행하는 루프
void AlchemyWorkshop::OpenPotionShop()
{
	int choice;
	string inputStr;

	while (true)
	{
		cout << "=== 포션 제작소 ===" << endl;
		cout << "1. 전체 레시피 보기" << endl;
		cout << "2. 포션 이름으로 검색" << endl;
		cout << "3. 재료로 검색" << endl;
		cout << "0. 돌아가기" << endl;
		cout << "선택: ";
		cin >> choice;

		if (choice == 0) // 0번을 누르면 반복 종료
			break;

		switch (choice)
		{
		case 1: ShowAllRecipes();
			break;

		case 2:
			cout << "검색할 포션 이름: ";
			cin >> inputStr;
			SearchByName(inputStr);
			break;

		case 3:
			cout << "검색할 재료: ";
			cin >> inputStr;
			SearchByIngredient(inputStr);
			break;

		default:
			cout << "※ 잘못된 입력입니다 ※" << endl;
			break;
		}
	}
}
