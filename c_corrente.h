#ifndef C_CORRENTE_H
#define C_CORRENTE_H

#include "conta.h"

class ContaCorrente : public Conta
{
private:
    double limiteChequeEspecial;

public:
    ContaCorrente(string numero, string titular, double saldo, double limite);

    bool sacar(double valor) override;
    void exibirDados() const override;
};

#endif