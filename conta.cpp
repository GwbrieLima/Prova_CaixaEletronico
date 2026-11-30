#include "conta.h"
#include <iostream>
using namespace std;

Conta::Conta(string numero, string titular, double saldo)
{
    this->numero = numero;
    this->titular = titular;
    this->saldo = saldo;
}

string Conta::getNumero() const
{
    return numero;
}

void Conta::depositar(double valor)
{
    if (valor > 0)
    {
        saldo += valor;
    }
}

double Conta::consultarSaldo() const
{
    return saldo;
}

void Conta::exibirDados() const
{
    cout << "Numero: " << numero << endl;
    cout << "Titular: " << titular << endl;
    cout << "Saldo: R$ " << saldo << endl;
}

Conta::~Conta()
{
}