#include <iostream>
#include <vector>
#include <memory>
#include <string>
#include <limits>

#include "conta.h"
#include "c_corrente.h"
#include "c_poupanca.h"

using namespace std;

int main()
{

    vector<unique_ptr<Conta>> contas;
    vector<string> historico;

    int opcao;

    do
    {
        cout << "\n===== CAIXA ELETRONICO =====" << endl;
        cout << "1 - Cadastrar conta" << endl;
        cout << "2 - Depositar" << endl;
        cout << "3 - Sacar" << endl;
        cout << "4 - Consultar saldo" << endl;
        cout << "5 - Aplicar juros" << endl;
        cout << "6 - Listar contas" << endl;
        cout << "7 - Historico" << endl;
        cout << "0 - Sair" << endl;
        cout << "Escolha: ";

        cin >> opcao;

        switch (opcao)
        {

        case 1:
        {
            int tipo;
            string numero, titular;
            double saldoInicial;

            cout << "\n=== CADASTRO DE CONTA ===" << endl;
            cout << "1 - Conta Corrente" << endl;
            cout << "2 - Conta Poupanca" << endl;
            cout << "Escolha o tipo: ";
            cin >> tipo;

            if (tipo != 1 && tipo != 2)
            {
                cout << "Tipo de conta invalido!" << endl;
                break;
            }

            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Numero da conta: ";
            getline(cin, numero);

            bool existe = false;

            for (const auto &conta : contas)
            {
                if (conta->getNumero() == numero)
                {
                    existe = true;
                    break;
                }
            }

            if (existe)
            {
                cout << "Esse numero de conta ja existe!" << endl;
                break;
            }

            cout << "Nome do titular: ";
            getline(cin, titular);

            cout << "Saldo inicial: ";
            cin >> saldoInicial;

            if (saldoInicial < 0)
            {
                cout << "Saldo inicial invalido!" << endl;
                break;
            }

            if (tipo == 1)
            {
                double limite;

                cout << "Limite de cheque especial: ";
                cin >> limite;

                if (limite < 0)
                {
                    cout << "Limite invalido!" << endl;
                    break;
                }

                contas.push_back(make_unique<ContaCorrente>(
                    numero, titular, saldoInicial, limite));
            }
            else
            {
                double taxa;

                cout << "Taxa de juros (%): ";
                cin >> taxa;

                if (taxa < 0)
                {
                    cout << "Taxa invalida!" << endl;
                    break;
                }

                contas.push_back(make_unique<ContaPoupanca>(
                    numero, titular, saldoInicial, taxa));
            }

            cout << "Conta cadastrada com sucesso!" << endl;
            break;
        }



        case 2:
        {
            string numero;
            double valor;

            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Numero da conta: ";
            getline(cin, numero);

            Conta *encontrada = nullptr;

            for (auto &conta : contas)
            {
                if (conta->getNumero() == numero)
                {
                    encontrada = conta.get();
                    break;
                }
            }

            if (encontrada == nullptr)
            {
                cout << "Conta nao encontrada!" << endl;
                break;
            }

            cout << "Valor do deposito: ";
            cin >> valor;

            if (valor <= 0)
            {
                cout << "Valor invalido!" << endl;
                break;
            }

            encontrada->depositar(valor);
            historico.push_back("Deposito de R$ " + to_string(valor) + " na conta " + numero);

            cout << "Deposito realizado com sucesso!" << endl;
            break;
        }



        case 3:
        {
            string numero;
            double valor;

            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Numero da conta: ";
            getline(cin, numero);

            Conta *encontrada = nullptr;

            for (auto &conta : contas)
            {
                if (conta->getNumero() == numero)
                {
                    encontrada = conta.get();
                    break;
                }
            }

            if (encontrada == nullptr)
            {
                cout << "Conta nao encontrada!" << endl;
                break;
            }

            cout << "Valor do saque: ";
            cin >> valor;

            if (encontrada->sacar(valor))
            {
                cout << "Saque realizado com sucesso!" << endl;
                historico.push_back("Saque de R$ " + to_string(valor) + " na conta " + numero);
            }
            else
            {
                cout << "Saque nao permitido!" << endl;
            }

            break;
        }



        case 4:
        {
            string numero;

            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "\nNumero da conta: ";
            getline(cin, numero);

            Conta *encontrada = nullptr;

            for (auto &conta : contas)
            {
                if (conta->getNumero() == numero)
                {
                    encontrada = conta.get();
                    break;
                }
            }

            if (encontrada == nullptr)
            {
                cout << "Conta nao encontrada!" << endl;
                break;
            }

            cout << "\nSaldo atual: R$ " << encontrada->consultarSaldo() << endl;
            break;
        }



        case 5:
        {
            string numero;

            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "\nNumero da conta poupanca: ";
            getline(cin, numero);

            Conta *encontrada = nullptr;

            for (auto &conta : contas)
            {
                if (conta->getNumero() == numero)
                {
                    encontrada = conta.get();
                    break;
                }
            }

            if (encontrada == nullptr)
            {
                cout << "Conta nao encontrada!" << endl;
                break;
            }

            ContaPoupanca *poupanca = dynamic_cast<ContaPoupanca *>(encontrada);

            if (poupanca == nullptr)
            {
                cout << "Essa conta nao e uma poupanca!" << endl;
                break;
            }

            poupanca->aplicarJuros();
            historico.push_back("Juros aplicados na conta " + numero);
            cout << "Juros aplicados com sucesso!" << endl;
            cout << "Novo saldo: R$ " << poupanca->consultarSaldo() << endl;
            break;
        }



        case 6:
        {
            if (contas.empty())
            {
                cout << "Nenhuma conta cadastrada!" << endl;
                break;
            }

            cout << "\n===== CONTAS CADASTRADAS =====" << endl;

            for (const auto &conta : contas)
            {
                cout << "\n------------------------" << endl;
                conta->exibirDados();
            }

            break;
        }



        case 7:
        {
            if (historico.empty())
            {
                cout << "Nenhuma operacao registrada!" << endl;
                break;
            }

            cout << "\n===== HISTORICO DE TRANSACOES =====" << endl;

            for (const string &operacao : historico)
            {
                cout << operacao << endl;
            }

            break;
        }


        
        case 0:
            cout << "Encerrando o sistema..." << endl;
            break;

        default:
            cout << "Opcao invalida!" << endl;
        }

    } while (opcao != 0);

    return 0;
}