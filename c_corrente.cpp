#include "c_corrente.h"
#include <iostream>
using namespace std;

ContaCorrente::ContaCorrente(string numero, string titular, double saldo, double limite)
    : Conta(numero, titular, saldo)
{
    this->limiteChequeEspecial = limite;
}

bool ContaCorrente::sacar(double valor)
{
    if (valor > 0 && valor <= saldo + limiteChequeEspecial)
    {
        saldo -= valor;
        return true;
    }

    return false;
}

void ContaCorrente::exibirDados() const
{
    Conta::exibirDados();
    cout << "Limite de cheque especial: R$ " << limiteChequeEspecial << endl;
}