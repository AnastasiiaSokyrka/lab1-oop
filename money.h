#ifndef MONEY_H
#define MONEY_H

struct Money {
    int hrn;
    short kop;
};

void addMoney(Money &a, Money &b);
void multiplyMoney(Money &m, int count);
void roundMoney(Money &m);
void showMoney(Money &m);
int run();

#endif