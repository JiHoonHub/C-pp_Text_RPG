#pragma once

#include "PotionRecipe.h"
#include <vector>
#include <string>

class AlchemyWorkshop
{
private:
    // 가변 배열, 배열의 크기 조절을 위해 넣음
    std::vector<PotionRecipe> recipes;

public:
    
    AlchemyWorkshop(); // 생성자 선언

    void ShowAllRecipes(); // 모든 레시피 출력
    void SearchByName(std::string name); // 이름으로 검색
    void SearchByIngredient(std::string ingredient); // 재료로 검색
    
    // 모든 기능을 총괄하는 메인 메뉴 화면을 띄우는 함수
    void OpenPotionShop(); // Run,Start 대신 더 구체적인 이름으로 사용했음
};