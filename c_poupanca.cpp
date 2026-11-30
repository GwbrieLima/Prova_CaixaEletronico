#include "c_poupanca.h"
#include <iostream>
using namespace std;

ContaPoupanca::ContaPoupanca(string numero, string titular, double saldo, double taxa)
    : Conta(numero, titular, saldo)
{
    this->taxaJuros = taxa;
}

void ContaPoupanca::aplicarJuros()
{
    saldo += saldo * (taxaJuros / 100.0);
}

bool ContaPoupanca::sacar(double valor)
{
    if (valor > 0 && valor <= saldo)
    {
        saldo -= valor;
        return true;
    }

    return false;
}

void ContaPoupanca::exibirDados() const
{
    Conta::exibirDados();
    cout << "Taxa de juros: " << taxaJuros << "%" << endl;
}