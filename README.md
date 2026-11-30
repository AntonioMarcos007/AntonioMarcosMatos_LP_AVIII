# Sistema de Caixa Eletrônico (C++17 - LP)

Projeto desenvolvido pelo aluno Antonio Marcos Matos de Almeida para a disciplina de Linguagem de Programação em **C++17** orientada pelo Professor Evandro, implementando um sistema interativo de caixa eletrônico com foco em herança e polimorfismo.

## Funcionalidades e Regras do Sistema

* **Classe Abstrata `Conta`:** Define atributos e comportamentos comuns (`numero`, `titular`, `saldo`, depósito, consulta de saldo, exibição de dados e histórico de transações), tornando `sacar(double)` um método puramente virtual.
* **`ContaCorrente`:** Herda de `Conta`, permite saques utilizando o saldo em conta somado ao limite do cheque especial e exibe o limite disponível.
* **`ContaPoupanca`:** Herda de `Conta`, restringe saques ao saldo disponível e implementa `aplicarJuros()` para calcular e creditar rendimentos conforme a taxa configurada.
* **Validação e Histórico:** Trata entradas inválidas, normaliza valores monetários em centavos e registra as operações realizadas na conta.
* **Menu Interativo:** Permite cadastrar contas, depositar, sacar, consultar saldo/dados, aplicar juros, listar contas e visualizar o histórico.

## Estrutura do Repositório

* `AntonioMarcosMatos_LP_AVIII.cpp` — Implementação completa do sistema em arquivo único.
* `README.md` — Documentação do projeto.

## Como Compilar e Executar

### Requisitos
* Compilador compatível com **C++17** (ex.: `g++` via MSYS2/UCRT64 no Windows ou GCC no Linux).

### Compilação
```bash
g++ -std=c++17 -Wall -Wextra -pedantic AntonioMarcosMatos_LP_AVIII.cpp -o caixa_eletronico
```

### Execução
No Linux/macOS ou terminal compatível:
```bash
./caixa_eletronico
```

No Windows (Prompt de Comando / PowerShell):
```bat
.\caixa_eletronico.exe
```

## Cenários Sugeridos de Teste

1. **Cadastro de contas:** Criar uma Conta Corrente (com saldo inicial e limite de cheque especial) e uma Conta Poupança (com saldo inicial e taxa de juros).
2. **Regras de saque:** Testar um saque que utilize o cheque especial na Conta Corrente e comparar com um saque acima do saldo na Conta Poupança (deve ser recusado).
3. **Rendimento e extrato:** Aplicar juros na Conta Poupança (e testar a aplicação em uma Conta Corrente para validar o bloqueio) e consultar o histórico de transações.