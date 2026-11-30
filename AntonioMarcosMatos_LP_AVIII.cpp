#include <algorithm>
#include <cctype>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <limits>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>


namespace {

constexpr double LIMITE_MAXIMO_SISTEMA = 1'000'000'000'000.0;
constexpr double EPSILON = 1e-9;

double arredondarCentavos(double valor) {
    if (!std::isfinite(valor)) {
        return valor;
    }
    double ajustado = std::round(valor * 100.0) / 100.0;
    return (ajustado == 0.0) ? 0.0 : ajustado;
}

std::string formatarNumero(double valor) {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2) << arredondarCentavos(valor);
    return oss.str();
}

std::string formatarMoeda(double valor) {
    return "R$ " + formatarNumero(valor);
}

std::string trim(const std::string& texto) {
    const size_t inicio = texto.find_first_not_of(" \t\r\n");
    if (inicio == std::string::npos) {
        return "";
    }
    const size_t fim = texto.find_last_not_of(" \t\r\n");
    return texto.substr(inicio, fim - inicio + 1);
}

std::string paraMinusculo(std::string texto) {
    std::transform(texto.begin(), texto.end(), texto.begin(),
                   [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    return texto;
}

bool validarFormatoMonetario(const std::string& texto) {
    if (texto.empty()) {
        return false;
    }

    size_t idx = 0;
    if (texto[idx] == '+' || texto[idx] == '-') {
        idx++;
    }
    if (idx == texto.size()) {
        return false;
    }

    size_t digitosInteiros = 0;
    while (idx < texto.size() && std::isdigit(static_cast<unsigned char>(texto[idx]))) {
        digitosInteiros++;
        idx++;
    }
    if (digitosInteiros == 0) {
        return false;
    }

    if (idx == texto.size()) {
        return true;
    }

    if (texto[idx] != '.' && texto[idx] != ',') {
        return false;
    }

    idx++;
    size_t casasDecimais = 0;
    while (idx < texto.size() && std::isdigit(static_cast<unsigned char>(texto[idx]))) {
        casasDecimais++;
        idx++;
    }

    return (idx == texto.size()) && (casasDecimais >= 1 && casasDecimais <= 2);
}

bool lerTextoObrigatorio(const std::string& prompt, std::string& destino) {
    while (true) {
        std::cout << prompt;
        if (!std::getline(std::cin, destino)) {
            return false;
        }
        destino = trim(destino);
        if (!destino.empty()) {
            return true;
        }
        std::cout << "[ERRO] O campo nao pode ficar vazio.\n";
    }
}

bool lerInteiroIntervalo(const std::string& prompt, int minVal, int maxVal, int& destino) {
    while (true) {
        std::string entrada;
        std::cout << prompt;
        if (!std::getline(std::cin, entrada)) {
            return false;
        }
        entrada = trim(entrada);

        try {
            size_t pos = 0;
            int valor = std::stoi(entrada, &pos);
            if (pos != entrada.size()) {
                throw std::invalid_argument("caracteres invalidos apos o numero");
            }
            if (valor < minVal || valor > maxVal) {
                std::cout << "[ERRO] Informe um numero entre " << minVal << " e " << maxVal << ".\n";
                continue;
            }
            destino = valor;
            return true;
        } catch (const std::out_of_range&) {
            std::cout << "[ERRO] Numero fora da faixa permitida (" << minVal << " a " << maxVal << ").\n";
        } catch (const std::invalid_argument&) {
            std::cout << "[ERRO] Entrada inválida. Digite apenas um numero inteiro.\n";
        }
    }
}

bool lerValorMonetario(const std::string& prompt, double minVal, double maxVal, double& destino) {
    while (true) {
        std::string entrada;
        std::cout << prompt;
        if (!std::getline(std::cin, entrada)) {
            return false;
        }
        entrada = trim(entrada);

        if (!validarFormatoMonetario(entrada)) {
            std::cout << "[ERRO] Formato invalido. Digite um numero com ate 2 casas decimais.\n";
            continue;
        }

        std::replace(entrada.begin(), entrada.end(), ',', '.');

        try {
            size_t pos = 0;
            double valor = std::stod(entrada, &pos);
            if (pos != entrada.size() || !std::isfinite(valor)) {
                std::cout << "[ERRO] Valor numerico invalido.\n";
                continue;
            }

            valor = arredondarCentavos(valor);
            if (valor < minVal - EPSILON || valor > maxVal + EPSILON) {
                std::cout << "[ERRO] Valor fora do intervalo permitido ("
                          << formatarNumero(minVal) << " a " << formatarNumero(maxVal) << ").\n";
                continue;
            }

            destino = valor;
            return true;
        } catch (const std::exception&) {
            std::cout << "[ERRO] Nao foi possivel interpretar o valor informado.\n";
        }
    }
}

}


class Conta {
private:
    std::string numero;
    std::string titular;
    double saldo;
    std::vector<std::string> historico;

protected:
    void setSaldo(double novoSaldo) {
        saldo = arredondarCentavos(novoSaldo);
    }

public:
    Conta(const std::string& numero, const std::string& titular, double saldoInicial)
        : numero(numero), titular(titular), saldo(arredondarCentavos(saldoInicial)) {
        registrarTransacao("Abertura de conta | Saldo inicial: " + formatarMoeda(saldo));
    }

    virtual ~Conta() = default;

    std::string getNumero() const {
        return numero;
    }

    std::string getTitular() const {
        return titular;
    }

    void registrarTransacao(const std::string& evento) {
        historico.push_back(evento);
    }

    virtual void depositar(double valor) {
        valor = arredondarCentavos(valor);

        if (!std::isfinite(valor) || valor <= 0.0) {
            registrarTransacao("Deposito recusado: valor invalido");
            std::cout << "[ERRO] O valor do deposito deve ser maior que zero.\n";
            return;
        }

        double novoSaldo = arredondarCentavos(saldo + valor);
        if (!std::isfinite(novoSaldo) || novoSaldo > LIMITE_MAXIMO_SISTEMA) {
            registrarTransacao("Deposito recusado: excede limite maximo do sistema");
            std::cout << "[ERRO] Deposito recusado: ultrapassa o limite maximo suportado.\n";
            return;
        }

        setSaldo(novoSaldo);
        registrarTransacao("Deposito: +" + formatarMoeda(valor) +
                           " | Saldo atual: " + formatarMoeda(saldo));
        std::cout << "[OK] Deposito de " << formatarMoeda(valor) << " realizado com sucesso!\n";
    }


    virtual bool sacar(double valor) = 0;

    virtual double consultarSaldo() {
        registrarTransacao("Consulta de saldo | Saldo: " + formatarMoeda(saldo));
        return saldo;
    }


    double getSaldoAtual() const {
        return saldo;
    }

    virtual void exibirDados() const {
        std::cout << "Numero: " << numero << "\n";
        std::cout << "Titular: " << titular << "\n";
        std::cout << "Saldo: " << formatarMoeda(saldo) << "\n";
    }

    void exibirHistorico() const {
        std::cout << "\n--- Historico da Conta " << numero << " (" << titular << ") ---\n";
        if (historico.empty()) {
            std::cout << "Nenhuma transacao registrada.\n";
            return;
        }
        for (size_t i = 0; i < historico.size(); ++i) {
            std::cout << (i + 1) << ". " << historico[i] << "\n";
        }
    }
};


class ContaCorrente : public Conta {
private:
    double limiteChequeEspecial;

public:
    ContaCorrente(const std::string& numero,
                  const std::string& titular,
                  double saldoInicial,
                  double limiteChequeEspecial)
        : Conta(numero, titular, saldoInicial),
          limiteChequeEspecial(arredondarCentavos(limiteChequeEspecial)) {
        registrarTransacao("Limite de cheque especial definido: " +
                           formatarMoeda(this->limiteChequeEspecial));
    }

    double getLimiteChequeEspecial() const {
        return limiteChequeEspecial;
    }

    bool sacar(double valor) override {
        valor = arredondarCentavos(valor);

        if (!std::isfinite(valor) || valor <= 0.0) {
            registrarTransacao("Saque recusado: valor invalido");
            std::cout << "[ERRO] O valor do saque deve ser maior que zero.\n";
            return false;
        }

        double saldoAtual = getSaldoAtual();
        double totalDisponivel = saldoAtual + limiteChequeEspecial;

        if (valor > totalDisponivel + EPSILON) {
            registrarTransacao("Saque recusado (" + formatarMoeda(valor) +
                               "): excede saldo + cheque especial");
            std::cout << "[ERRO] Saldo e limite de cheque especial insuficientes.\n";
            return false;
        }

        setSaldo(saldoAtual - valor);
        registrarTransacao("Saque (Conta Corrente): -" + formatarMoeda(valor) +
                           " | Saldo atual: " + formatarMoeda(getSaldoAtual()));
        std::cout << "[OK] Saque de " << formatarMoeda(valor) << " realizado com sucesso!\n";
        return true;
    }

    void exibirDados() const override {
        double saldoAtual = getSaldoAtual();
        double limiteRestante = (saldoAtual < 0.0)
                                    ? std::max(0.0, limiteChequeEspecial + saldoAtual)
                                    : limiteChequeEspecial;

        std::cout << "\n========== CONTA CORRENTE ==========\n";
        Conta::exibirDados();
        std::cout << "Limite cheque especial: " << formatarMoeda(limiteChequeEspecial) << "\n";
        std::cout << "Limite disponivel: " << formatarMoeda(limiteRestante) << "\n";
        std::cout << "Total disponivel para saque: "
                  << formatarMoeda(std::max(0.0, saldoAtual + limiteChequeEspecial)) << "\n";
        std::cout << "====================================\n";
    }
};


class ContaPoupanca : public Conta {
private:
    double taxaJuros;

public:
    ContaPoupanca(const std::string& numero,
                  const std::string& titular,
                  double saldoInicial,
                  double taxaJuros)
        : Conta(numero, titular, saldoInicial),
          taxaJuros(arredondarCentavos(taxaJuros)) {
        registrarTransacao("Taxa de juros configurada: " + formatarNumero(this->taxaJuros) + "%");
    }

    double getTaxaJuros() const {
        return taxaJuros;
    }

    bool sacar(double valor) override {
        valor = arredondarCentavos(valor);

        if (!std::isfinite(valor) || valor <= 0.0) {
            registrarTransacao("Saque recusado: valor inválido");
            std::cout << "[ERRO] O valor do saque deve ser maior que zero.\n";
            return false;
        }

        double saldoAtual = getSaldoAtual();
        if (valor > saldoAtual + EPSILON) {
            registrarTransacao("Saque recusado (" + formatarMoeda(valor) +
                               "): saldo insuficiente na poupanca");
            std::cout << "[ERRO] Saldo insuficiente. A Conta Poupanca nao possui cheque especial.\n";
            return false;
        }

        setSaldo(saldoAtual - valor);
        registrarTransacao("Saque (Conta Poupanca): -" + formatarMoeda(valor) +
                           " | Saldo atual: " + formatarMoeda(getSaldoAtual()));
        std::cout << "[OK] Saque de " << formatarMoeda(valor) << " realizado com sucesso!\n";
        return true;
    }

    void aplicarJuros() {
        double saldoAtual = getSaldoAtual();

        if (saldoAtual <= 0.0) {
            registrarTransacao("Aplicacao de juros recusada: saldo zerado");
            std::cout << "[AVISO] Juros nao aplicados. O saldo precisa ser maior que zero.\n";
            return;
        }

        if (taxaJuros <= 0.0) {
            registrarTransacao("Aplicacao de juros recusada: taxa de juros zerada");
            std::cout << "[AVISO] Juros nao aplicados. A taxa de juros e 0%.\n";
            return;
        }

        double rendimentoBruto = saldoAtual * (taxaJuros / 100.0);
        if (!std::isfinite(rendimentoBruto)) {
            registrarTransacao("Aplicacao de juros recusada: erro de cálculo");
            std::cout << "[ERRO] Rendimento invalido.\n";
            return;
        }

        double rendimento = arredondarCentavos(rendimentoBruto);
        if (rendimento < 0.01) {
            registrarTransacao("Aplicacao de juros recusada: rendimento inferior a R$ 0.01");
            std::cout << "[AVISO] Rendimento inferior a R$ 0.01. Nenhum valor creditado.\n";
            return;
        }

        double novoSaldo = arredondarCentavos(saldoAtual + rendimento);
        if (!std::isfinite(novoSaldo) || novoSaldo > LIMITE_MAXIMO_SISTEMA) {
            registrarTransacao("Aplicacao de juros recusada: excede limite maximo do sistema");
            std::cout << "[ERRO] O novo saldo ultrapassaria o limite maximo do sistema.\n";
            return;
        }

        setSaldo(novoSaldo);
        registrarTransacao("Juros aplicados (" + formatarNumero(taxaJuros) + "%): +" +
                           formatarMoeda(rendimento) + " | Saldo atual: " +
                           formatarMoeda(getSaldoAtual()));
        std::cout << "[OK] Juros aplicados! Rendimento: " << formatarMoeda(rendimento) << "\n";
    }

    void exibirDados() const override {
        std::cout << "\n========== CONTA POUPANCA ==========\n";
        Conta::exibirDados();
        std::cout << "Taxa de juros: " << formatarNumero(taxaJuros) << "%\n";
        std::cout << "====================================\n";
    }
};


namespace {

Conta* localizarConta(const std::vector<std::unique_ptr<Conta>>& contas, const std::string& numero) {
    auto it = std::find_if(contas.begin(), contas.end(),
                           [&numero](const std::unique_ptr<Conta>& c) {
                               return c->getNumero() == numero;
                           });
    return (it != contas.end()) ? it->get() : nullptr;
}

bool selecionarConta(const std::vector<std::unique_ptr<Conta>>& contas, Conta*& contaSelecionada) {
    contaSelecionada = nullptr;

    if (contas.empty()) {
        std::cout << "\n[AVISO] Nenhuma conta cadastrada no sistema.\n";
        return true;
    }

    std::string numero;
    if (!lerTextoObrigatorio("Numero da conta: ", numero)) {
        return false;
    }

    contaSelecionada = localizarConta(contas, numero);
    if (!contaSelecionada) {
        std::cout << "[ERRO] Conta nao encontrada.\n";
    }
    return true;
}

bool opCadastrarConta(std::vector<std::unique_ptr<Conta>>& contas) {
    std::cout << "\n========== CADASTRAR CONTA ==========\n";
    std::cout << "1 - Conta Corrente\n";
    std::cout << "2 - Conta Poupanca\n";
    std::cout << "0 - Voltar ao menu\n";

    int tipo = 0;
    if (!lerInteiroIntervalo("Escolha o tipo de conta: ", 0, 2, tipo)) {
        return false;
    }
    if (tipo == 0) {
        return true;
    }

    std::string numero;
    while (true) {
        if (!lerTextoObrigatorio("Numero da conta (ou CANCELAR): ", numero)) {
            return false;
        }
        if (paraMinusculo(numero) == "cancelar") {
            std::cout << "Cadastro cancelado.\n";
            return true;
        }
        if (localizarConta(contas, numero) != nullptr) {
            std::cout << "[ERRO] Ja existe uma conta com este numero. Tente outro.\n";
            continue;
        }
        break;
    }

    std::string titular;
    if (!lerTextoObrigatorio("Nome do titular: ", titular)) {
        return false;
    }

    double saldoInicial = 0.0;
    if (!lerValorMonetario("Saldo inicial (R$): ", 0.0, LIMITE_MAXIMO_SISTEMA, saldoInicial)) {
        return false;
    }

    if (tipo == 1) {
        double limite = 0.0;
        if (!lerValorMonetario("Limite do cheque especial (R$): ", 0.0, LIMITE_MAXIMO_SISTEMA, limite)) {
            return false;
        }
        contas.push_back(std::make_unique<ContaCorrente>(numero, titular, saldoInicial, limite));
        std::cout << "[OK] Conta Corrente cadastrada com sucesso!\n";
    } else {
        double taxa = 0.0;
        if (!lerValorMonetario("Taxa de juros (%): ", 0.0, 100.0, taxa)) {
            return false;
        }
        contas.push_back(std::make_unique<ContaPoupanca>(numero, titular, saldoInicial, taxa));
        std::cout << "[OK] Conta Poupanca cadastrada com sucesso!\n";
    }

    return true;
}

bool opDepositar(std::vector<std::unique_ptr<Conta>>& contas) {
    Conta* conta = nullptr;
    if (!selecionarConta(contas, conta)) {
        return false;
    }
    if (!conta) {
        return true;
    }

    double valor = 0.0;
    if (!lerValorMonetario("Valor do deposito (R$): ", 0.01, LIMITE_MAXIMO_SISTEMA, valor)) {
        return false;
    }

    conta->depositar(valor);
    return true;
}

bool opSacar(std::vector<std::unique_ptr<Conta>>& contas) {
    Conta* conta = nullptr;
    if (!selecionarConta(contas, conta)) {
        return false;
    }
    if (!conta) {
        return true;
    }

    double valor = 0.0;
    if (!lerValorMonetario("Valor do saque (R$): ", 0.01, LIMITE_MAXIMO_SISTEMA, valor)) {
        return false;
    }

    conta->sacar(valor);
    return true;
}

bool opConsultarSaldo(std::vector<std::unique_ptr<Conta>>& contas) {
    Conta* conta = nullptr;
    if (!selecionarConta(contas, conta)) {
        return false;
    }
    if (!conta) {
        return true;
    }

    double saldo = conta->consultarSaldo();
    std::cout << "Saldo atual: " << formatarMoeda(saldo) << "\n";
    conta->exibirDados();
    return true;
}

bool opAplicarJuros(std::vector<std::unique_ptr<Conta>>& contas) {
    Conta* conta = nullptr;
    if (!selecionarConta(contas, conta)) {
        return false;
    }
    if (!conta) {
        return true;
    }

    auto* poupanca = dynamic_cast<ContaPoupanca*>(conta);
    if (!poupanca) {
        conta->registrarTransacao("Aplicacao de juros recusada: operacao exclusiva de Conta Poupanca");
        std::cout << "[ERRO] Aplicacao de juros permitida apenas em Conta Poupanca.\n";
        return true;
    }

    poupanca->aplicarJuros();
    return true;
}

void opListarContas(const std::vector<std::unique_ptr<Conta>>& contas) {
    if (contas.empty()) {
        std::cout << "\n[AVISO] Nenhuma conta cadastrada.\n";
        return;
    }

    std::cout << "\n============== CONTAS CADASTRADAS ==============\n";
    for (const auto& conta : contas) {
        conta->exibirDados();
    }
}

bool opExibirHistorico(const std::vector<std::unique_ptr<Conta>>& contas) {
    Conta* conta = nullptr;
    if (!selecionarConta(contas, conta)) {
        return false;
    }
    if (!conta) {
        return true;
    }

    conta->exibirHistorico();
    return true;
}

void exibirMenuPrincipal() {
    std::cout << "\n=============== CAIXA ELETRONICO ===============\n";
    std::cout << "1 - Cadastrar conta\n";
    std::cout << "2 - Realizar deposito\n";
    std::cout << "3 - Efetuar saque\n";
    std::cout << "4 - Consultar saldo atual e os dados da conta\n";
    std::cout << "5 - Aplicar juros na poupanca\n";
    std::cout << "6 - Listar contas\n";
    std::cout << "7 - Consultar historico de transacoes\n";
    std::cout << "0 - Sair\n";
    std::cout << "================================================\n";
}

}

int main() {
    std::vector<std::unique_ptr<Conta>> contas;
    std::cout << "Bem-vindo ao Sistema de Caixa Eletronico!\n";

    while (true) {
        exibirMenuPrincipal();

        int opcao = 0;
        if (!lerInteiroIntervalo("Escolha uma opcao: ", 0, 7, opcao)) {
            std::cout << "\nEntrada encerrada. Finalizando o sistema com seguranca.\n";
            break;
        }

        if (opcao == 0) {
            std::cout << "Encerrando o sistema. Ate logo!\n";
            break;
        }

        bool continuar = true;
        switch (opcao) {
            case 1: continuar = opCadastrarConta(contas); break;
            case 2: continuar = opDepositar(contas); break;
            case 3: continuar = opSacar(contas); break;
            case 4: continuar = opConsultarSaldo(contas); break;
            case 5: continuar = opAplicarJuros(contas); break;
            case 6: opListarContas(contas); break;
            case 7: continuar = opExibirHistorico(contas); break;
        }

        if (!continuar) {
            std::cout << "\nEntrada encerrada. Finalizando o sistema com seguranca.\n";
            break;
        }
    }

    return 0;
}