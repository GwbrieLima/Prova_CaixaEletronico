#ifndef C_POUPANCA_H
#define C_POUPANCA_H

#include "conta.h"

class ContaPoupanca : public Conta
{
private:
    double taxaJuros;

public:
    ContaPoupanca(string numero, string titular, double saldo, double taxa);

    void aplicarJuros();
    bool sacar(double valor) override;
    void exibirDados() const override;
};

#endif