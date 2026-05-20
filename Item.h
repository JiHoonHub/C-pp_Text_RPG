#pragma once

#include <iostream>
#include <string>

struct Item 
{
    std::string name;
    int price;
    
    void PrintInfo() const // 아이템 정보 출력
    {
        std::cout << name << " (" << price << "G)";
    }
};