#ifndef CONTA_H
#define CONTA_H

#include <string>
using namespace std;

class Conta
{
protected:
    string numero;
    string titular;
    double saldo;

public:
    Conta(string numero, string titular, double saldo);

    string getNumero() const;

    virtual void depositar(double valor);
    virtual bool sacar(double valor) = 0;

    double consultarSaldo() const;
    virtual void exibirDados() const;

    virtual ~Conta();
};

#endif