#pragma once
#include <iostream>
#include <vector>
#include <string>

class PotionRecipe
{
public:
    std::string potionName;
    std::vector<std::string> ingredients;


    PotionRecipe(const std::string& name, const std::vector<std::string>& ingredients)
        : potionName(name)
        , ingredients(ingredients) {
    }
};

class AlchemyWorkshop
{
private:
    std::vector<PotionRecipe> recipes;

public:

    void addRecipe(const std::string& name, const std::vector<std::string>& ingredients)
    {
        recipes.push_back(PotionRecipe(name, ingredients));
        std::cout << ">> 새로운 레시피 '" << name << "'이(가) 추가되었습니다." << std::endl;
    }


    void displayAllRecipes() const
    {
        if (recipes.empty())
        {
            std::cout << "아직 등록된 레시피가 없습니다." << std::endl;
            return;
        }

        std::cout << "\n--- [ 전체 레시피 목록 ] ---" << std::endl;
        for (size_t i = 0; i < recipes.size(); ++i)
        {
            std::cout << "- 물약 이름: " << recipes[i].potionName << std::endl;
            std::cout << "  > 필요 재료: ";


            for (size_t j = 0; j < recipes[i].ingredients.size(); ++j)
            {
                std::cout << recipes[i].ingredients[j];

                if (j < recipes[i].ingredients.size() - 1)
                {
                    std::cout << ", ";
                }
            }
            std::cout << std::endl;
        }
        std::cout << "---------------------------\n";
    }

    void SearchByname()
    {
        std::cout << "1. 물약 이름으로 검색" << std::endl;
        std::string Pname;
        std::cout << "검색할 물약 이름: ";
        std::cin >> Pname; // 띄어쓰기 에러 발생
        std::cin.ignore(10000, '\n');
        std::getline(std::cin, Pname);

        for (int i = 0; i < recipes.size(); i++)
        {
            if (recipes.empty())  //->레시피 벡터가 비어있다면
            {
                std::cout << "아직 등록된 레시피가 없습니다." << std::endl;
                return; //->함수 탈출
            }
            else if (recipes[i].potionName == Pname)
            {
                std::cout << "[" << Pname << "]" << "레시피를 찾았습니다." << std::endl;
                std::cout << "재료: ";
                for (int j = 0; j < recipes[i].ingredients.size(); j++)
                {
                    std::cout << recipes[i].ingredients[j];

                    if (j < recipes[i].ingredients.size() - 1)
                    {
                        std::cout << ", ";  // 여러 단어 시 , 추가해서 가독성 확보
                    }
                    else
                    {
                        std::cout << std::endl; // 단어 갯수 끝날 시 다음 줄로
                    }
                }
                break;
            }
            else
            {
                std::cout << "[" << Pname << "]" << "레시피를 찾을 수 없습니다." << std::endl;
            }
        }
    }

    void SearchByIng()
    {
        std::string PingredientName;
        std::cout << "해당 재료가 들어있는 물약리스트를 출력합니다" << std::endl;
        std::cout << "찾을 재료 이름: ";
        std::cin >> PingredientName;

        bool found = false;
        for (int i = 0; i < recipes.size(); i++) // 모든 레시피 확인(size())
        {
            // i번째 레시피 안에 들어있는 재료를 확인
            for (int j = 0; j < recipes[i].ingredients.size(); j++)
            {
                // 현재 j(재료)가 입력한 재료(ingredientName)와 같은지 확인
                if (recipes[i].ingredients[j] == PingredientName)
                {
                    if (!found)
                    {
                        std::cout << std::endl;
                        std::cout << "[" << PingredientName <<
                            "] 재료가 포함된 물약 목록: " << std::endl;
                    }
                    std::cout << "-> " << recipes[i].potionName << std::endl;
                    found = true;
                    break;
                }
            }
        }
        if (!found)
        {
            std::cout << "[" << PingredientName << "]" << "이(가) 포함된 물약을 찾을 수 없습니다." << std::endl;
        }
    }


};