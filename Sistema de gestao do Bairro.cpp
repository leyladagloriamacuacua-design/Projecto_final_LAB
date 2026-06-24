#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>

using namespace std;

//================ ESTRUTURAS =================

struct Morador {
    int id;
    string nome;
    string quarteirao;
    string casa;
    string telefone;
    string profissao;
};

struct Ocorrencia {
    int id;
    string descricao;
    string local;
    string status;
};

//================ VETORES GLOBAIS =================

vector<Morador> moradores;
vector<Ocorrencia> ocorrencias;

//================ FUNÇÕES DE ARQUIVO (PERSISTÊNCIA) =================

void carregarMoradores() {
    ifstream ficheiro("moradores.txt");
    if (!ficheiro.is_open()) return;

    moradores.clear();
    string linha;
    while (getline(ficheiro, linha)) {
        if (linha.empty()) continue;
        stringstream ss(linha);
        Morador m;
        string id_str;

        getline(ss, id_str, ';');
        stringstream converter(id_str);
        if (!(converter >> m.id)) continue; // Conversão segura para C++ antigo
        
        getline(ss, m.nome, ';');
        getline(ss, m.quarteirao, ';');
        getline(ss, m.casa, ';');
        getline(ss, m.telefone, ';');
        getline(ss, m.profissao); 

        moradores.push_back(m);
    }
    ficheiro.close();
}

void salvarMoradoresFicheiro() {
    ofstream ficheiro("moradores.txt", ios::trunc); 
    for (size_t i = 0; i < moradores.size(); i++) {
        ficheiro << moradores[i].id << ";"
                 << moradores[i].nome << ";"
                 << moradores[i].quarteirao << ";"
                 << moradores[i].casa << ";"
                 << moradores[i].telefone << ";"
                 << moradores[i].profissao << endl;
    }
    ficheiro.close();
}

void carregarOcorrencias() {
    ifstream ficheiro("ocorrencias.txt");
    if (!ficheiro.is_open()) return;

    ocorrencias.clear();
    string linha;
    while (getline(ficheiro, linha)) {
        if (linha.empty()) continue;
        stringstream ss(linha);
        Ocorrencia o;
        string id_str;

        getline(ss, id_str, ';');
        stringstream converter(id_str);
        if (!(converter >> o.id)) continue;
        
        getline(ss, o.descricao, ';');
        getline(ss, o.local, ';');
        getline(ss, o.status); 

        ocorrencias.push_back(o);
    }
    ficheiro.close();
}

void salvarOcorrenciasFicheiro() {
    ofstream ficheiro("ocorrencias.txt", ios::trunc); 
    for (size_t i = 0; i < ocorrencias.size(); i++) {
        ficheiro << ocorrencias[i].id << ";"
                 << ocorrencias[i].descricao << ";"
                 << ocorrencias[i].local << ";"
                 << ocorrencias[i].status << endl;
    }
    ficheiro.close();
}

//================ FUNÇÕES DE VALIDAÇÃO =================

bool idMoradorExiste(int id) {
    for (size_t i = 0; i < moradores.size(); i++) {
        if (moradores[i].id == id) return true;
    }
    return false;
}

bool idOcorrenciaExiste(int id) {
    for (size_t i = 0; i < ocorrencias.size(); i++) {
        if (ocorrencias[i].id == id) return true;
    }
    return false;
}

//================ MÓDULO: MORADORES =================

void cadastrarMorador() {
    Morador m;

    cout << "\nID do Morador: ";
    if (!(cin >> m.id)) {
        cout << "\nErro: ID inválido!\n";
        cin.clear();
        string lixo;
        getline(cin, lixo);
        return;
    }
    cin.ignore();

    if (idMoradorExiste(m.id)) {
        cout << "\nErro: Já existe um morador cadastrado com este ID!\n";
        return;
    }

    cout << "Nome: ";
    getline(cin, m.nome);

    cout << "Quarteirao: ";
    getline(cin, m.quarteirao);

    cout << "Casa: ";
    getline(cin, m.casa);

    cout << "Telefone: ";
    getline(cin, m.telefone);

    cout << "Profissao: ";
    getline(cin, m.profissao);

    moradores.push_back(m);
    salvarMoradoresFicheiro();

    cout << "\nMorador cadastrado com sucesso!\n";
}

void listarMoradores() {
    if(moradores.empty()) {
        cout << "\nNenhum morador cadastrado.\n";
        return;
    }

    cout << "\n===== LISTA DE MORADORES =====\n";
    for(size_t i = 0; i < moradores.size(); i++) {
        cout << "\nID: " << moradores[i].id;
        cout << "\nNome: " << moradores[i].nome;
        cout << "\nQuarteirao: " << moradores[i].quarteirao;
        cout << "\nCasa: " << moradores[i].casa;
        cout << "\nTelefone: " << moradores[i].telefone;
        cout << "\nProfissao: " << moradores[i].profissao;
        cout << "\n---------------------\n";
    }
}

void editarMorador() {
    int id;
    cout << "\nDigite o ID do morador que deseja editar: ";
    if (!(cin >> id)) {
        cin.clear();
        string lixo;
        getline(cin, lixo);
        cout << "\nID inválido.\n";
        return;
    }
    cin.ignore();

    for(size_t i = 0; i < moradores.size(); i++) {
        if(moradores[i].id == id) {
            cout << "\n--- Editando: " << moradores[i].nome << " ---\n";

            cout << "Novo Nome: ";
            getline(cin, moradores[i].nome);

            cout << "Novo Quarteirao: ";
            getline(cin, moradores[i].quarteirao);

            cout << "Nova Casa: ";
            getline(cin, moradores[i].casa);

            cout << "Novo Telefone: ";
            getline(cin, moradores[i].telefone);

            cout << "Nova Profissao: ";
            getline(cin, moradores[i].profissao);

            salvarMoradoresFicheiro();
            cout << "\nDados atualizados com sucesso!\n";
            return;
        }
    }
    cout << "\nMorador não encontrado.\n";
}

void removerMorador() {
    int id;
    cout << "\nDigite o ID do morador a remover: ";
    if (!(cin >> id)) {
        cin.clear();
        string lixo;
        getline(cin, lixo);
        cout << "\nID inválido.\n";
        return;
    }
    cin.ignore();

    for(size_t i = 0; i < moradores.size(); i++) {
        if(moradores[i].id == id) {
            moradores.erase(moradores.begin() + i);
            salvarMoradoresFicheiro();
            cout << "\nMorador removido com sucesso!\n";
            return;
        }
    }
    cout << "\nMorador não encontrado.\n";
}

void pesquisarProfissao() {
    string profissao;
    bool encontrou = false;

    cout << "\nDigite a profissao para pesquisa: ";
    getline(cin, profissao);

    cout << "\n=== RESULTADOS DA PESQUISA ===\n";
    for(size_t i = 0; i < moradores.size(); i++) {
        if(moradores[i].profissao == profissao) {
            cout << "\nNome: " << moradores[i].nome;
            cout << "\nTelefone: " << moradores[i].telefone;
            cout << "\nQuarteirao: " << moradores[i].quarteirao;
            cout << "\n----------------\n";
            encontrou = true;
        }
    }

    if(!encontrou)
        cout << "\nNenhum profissional encontrado com essa especialidade.\n";
}

//================ MÓDULO: OCORRÊNCIAS =================

void registrarOcorrencia() {
    Ocorrencia o;

    cout << "\nID da ocorrencia: ";
    if (!(cin >> o.id)) {
        cout << "\nErro: ID inválido!\n";
        cin.clear();
        string lixo;
        getline(cin, lixo);
        return;
    }
    cin.ignore();

    if (idOcorrenciaExiste(o.id)) {
        cout << "\nErro: Já existe uma ocorrência registrada com este ID!\n";
        return;
    }

    cout << "Descricao: ";
    getline(cin, o.descricao);

    cout << "Local: ";
    getline(cin, o.local);

    o.status = "Pendente";

    ocorrencias.push_back(o);
    salvarOcorrenciasFicheiro();

    cout << "\nOcorrencia registrada com sucesso!\n";
}

void listarOcorrencias() {
    if(ocorrencias.empty()) {
        cout << "\nNenhuma ocorrencia encontrada.\n";
        return;
    }

    cout << "\n===== LISTA DE OCORRENCIAS =====\n";
    for(size_t i = 0; i < ocorrencias.size(); i++) {
        cout << "\nID: " << ocorrencias[i].id;
        cout << "\nDescricao: " << ocorrencias[i].descricao;
        cout << "\nLocal: " << ocorrencias[i].local;
        cout << "\nStatus: " << ocorrencias[i].status;
        cout << "\n--------------------\n";
    }
}

void atualizarStatus() {
    int id;

    cout << "\nDigite o ID da ocorrencia: ";
    if (!(cin >> id)) {
        cin.clear();
        string lixo;
        getline(cin, lixo);
        cout << "\nID inválido.\n";
        return;
    }
    cin.ignore();

    for(size_t i = 0; i < ocorrencias.size(); i++) {
        if(ocorrencias[i].id == id) {
            ocorrencias[i].status = "Resolvido";
            salvarOcorrenciasFicheiro();
            cout << "\nStatus atualizado para 'Resolvido' com sucesso!\n";
            return;
        }
    }

    cout << "\nOcorrencia nao encontrada.\n";
}

//================ CONTROLADOR PRINCIPAL =================

int main() {
    carregarMoradores();
    carregarOcorrencias();

    int opcao;

    do {
        cout << "\n======================================";
        cout << "\n    SISTEMA DE GESTAO DO BAIRRO";
        cout << "\n======================================";
        cout << "\n[1] Cadastrar Morador";
        cout << "\n[2] Listar Moradores";
        cout << "\n[3] Editar Morador";
        cout << "\n[4] Remover Morador";
        cout << "\n[5] Procurar por Profissao";
        cout << "\n[6] Registrar Ocorrencia";
        cout << "\n[7] Listar Ocorrencias";
        cout << "\n[8] Resolver Ocorrencia (Status)";
        cout << "\n[0] Sair do Programa";
        cout << "\n======================================";
        cout << "\nEscolha uma opcao: ";
        
        if (!(cin >> opcao)) {
            cout << "\nOpcao inválida! Digite apenas números.\n";
            cin.clear(); 
            string lixo;
            getline(cin, lixo); // Limpa o buffer de forma compatível
            opcao = -1; 
            continue;
        }
        cin.ignore(); 

        switch(opcao) {
            case 1: cadastrarMorador(); break;
            case 2: listarMoradores(); break;
            case 3: editarMorador(); break;
            case 4: removerMorador(); break;
            case 5: pesquisarProfissao(); break;
            case 6: registrarOcorrencia(); break;
            case 7: listarOcorrencias(); break;
            case 8: atualizarStatus(); break;
            case 0: cout << "\nSistema encerrado. Até logo!\n"; break;
            default: cout << "\nOpção inválida! Tente novamente.\n";
        }

    } while(opcao != 0);

    return 0;
}
