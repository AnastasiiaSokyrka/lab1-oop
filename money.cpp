#include "money.h"
#include <iostream>
#include <fstream>

using namespace std;

void addMoney(Money &a, Money &b){
    a.hrn += b.hrn;
    a.kop += b.kop;

    if(a.kop >= 100){
        a.hrn += a.kop / 100;
        a.kop %= 100;
    }
}

void multiplyMoney(Money &m, int count){
    int tempKop = m.kop * count;

    m.hrn = m.hrn * count + tempKop / 100;
    m.kop = tempKop % 100;
}

void roundMoney(Money &m){
    int lastDigit = m.kop % 10;

    if(lastDigit >= 5)
        m.kop += 10 - lastDigit;
    else
        m.kop -= lastDigit;

    if(m.kop >= 100){
        m.hrn += 1;
        m.kop -= 100;
    }
}

void showMoney(Money &m){
    cout << m.hrn << " грн " << m.kop << " коп" << endl;
}

int run(){

    string product;
    int hrnValue, quantity;
    short kopValue;

    ifstream file("prices.txt");

    if(!file){
        cout << "Не вдалося відкрити файл" << endl;
        return 1;
    }

    Money total = {0,0};
    Money price = {0,0};

    string line;

while(getline(file, line)){

    int hrnValue, quantity;
    short kopValue;

    if(sscanf(line.c_str(), "%*[^0-9]%d %hd %d", &hrnValue, &kopValue, &quantity) != 3)
        continue;

    if(hrnValue < 0 || kopValue < 0 || quantity < 0){
        cout << "Помилка: від'ємні дані" << endl;
        return 1;
    }

    price = {hrnValue, kopValue};

    multiplyMoney(price, quantity);
    addMoney(total, price);
}

    cout << "Сума без округлення: ";
    showMoney(total);

    roundMoney(total);

    cout << "Сума до оплати: ";
    showMoney(total);

    file.close();

    return 0;
}