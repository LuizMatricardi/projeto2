#include <iostream>
#include <cstring>
#include <fstream>

#define N 1000
#define A 1000

int posTutor = 0;
int posA = 0;
int idTutor = 1;
int codAnimal = 20;

using namespace std;

struct Tutor{
    int animais;
    int id;
    char nome[50];
    char endereco[80];
};

struct Servico {
    char banho[20];
    char tosa[20];
};

struct Animal{
    int codigo;
    char nome[30];
    char especie[30];
    int idade;
    Tutor tutor;
    Servico servico;
};

void mostrarMenu(){
    cout << "-------------- MENU DE OPCOES ----------\n";
    cout << "1 - Cadastrar Tutor\n";
    cout << "2 - Mostrar Tutores cadastrados\n";
    cout << "3 - Cadastrar Animal\n";
    cout << "4 - Mostrar Animais cadastrados\n";
    cout << "5 - Buscar animais por tutor\n";
    cout << "6 - Relatorio Geral\n";
    cout << "7 - Salvar informacoes\n";
    cout << "8 - Carregar informacoes\n";
    cout << "9 - Sair\n";
    cout << "Digite sua opcao: ";
}

void mostrar(Tutor vet[]){
    for(int i=0; i < posTutor; i++){
        cout << "ID do Tutor: " << vet[i].id << endl;
        cout << "Nome: " << vet[i].nome << endl;
        cout << "Endereco: " << vet[i].endereco << endl;
    }
}

void cadastrar(Tutor *t){
    cout << "Digite o nome: ";
    cin.ignore();
    cin.getline(t->nome, 50);

    cout << "Digite o endereco: ";
    cin.getline(t->endereco, 80);

    t->id = idTutor++;
    t->animais = 0;
}

void adicionarTutor(Tutor vet[], Tutor t){
    if(posTutor < N)
        vet[posTutor++] = t;
    else
        cout << "Lista cheia. Tutor nao adicionado.\n";
}

void mostrarA(Animal vet[]){
    for(int i=0; i < posA; i++){
        cout << "Codigo do Animal: " << vet[i].codigo << endl;
        cout << "Nome: " << vet[i].nome << endl;
        cout << "Especie: " << vet[i].especie << endl;
        cout << "Idade: " << vet[i].idade << endl;
        cout << "Servico de banho: " << vet[i].servico.banho << endl;
        cout << "Servico de tosa: " << vet[i].servico.tosa << endl;
    }
}

void cadastrarA(Animal *an, Tutor vet[]){
    cin.ignore();

    cout << "Digite o nome do animal: ";
    cin.getline(an->nome, 30);

    cout << "Digite a especie: ";
    cin.getline(an->especie, 30);

    cout << "Digite a idade: ";
    cin >> an->idade;

    cout << "Digite o ID do tutor: ";
    int idT;
    cin >> idT;

    for(int i = 0; i < posTutor; i++){
        if(idT == vet[i].id){
            an->tutor = vet[i];
            vet[i].animais++;
        }
    }

    cin.ignore();

    cout << "Tipo de banho (ex: Completo):";
    cin.getline(an->servico.banho, 20);

    cout << "Tipo de tosa (ex: Higienica): ";
    cin.getline(an->servico.tosa, 20);

    an->codigo = codAnimal++;
}

void adicionarAnimal(Animal vet[], Animal an){
    if(posA < A)
        vet[posA++] = an;
    else
        cout << "Lista cheia. Animal nao adicionado.\n";
}

void buscarAnimais(int id, Animal vet[]){
    for(int i=0; i < posA; i++){
        if(id == vet[i].tutor.id){
            cout << "Animal: " << vet[i].nome << endl;
            cout << " Especie: " << vet[i].especie << endl;
        }
    }
}

void relatorio(Tutor vet[]){
    for(int i=0; i < posTutor; i++){
        cout << "Tutor: " << vet[i].nome << endl;
        cout << "Animais cadastrados: " << vet[i].animais << endl;
    }
}

void salvarDados(Tutor vetT[], Animal vetA[]){
    ofstream arqTutor("vetorTutor.bin", ios::binary);
    ofstream arqAnimal("vetorAnimal.bin", ios::binary);

    if(!arqTutor || !arqAnimal){
        cout << "Erro ao criar arquivos!\n";
        return;
    }


    arqTutor.write((char*)&posTutor, sizeof(int));
    arqTutor.write((char*)&idTutor, sizeof(int));
    arqTutor.write((char*)vetT, sizeof(Tutor) * posTutor);

    arqAnimal.write((char*)&posA, sizeof(int));
    arqAnimal.write((char*)&codAnimal, sizeof(int));
    arqAnimal.write((char*)vetA, sizeof(Animal) * posA);

    cout << "Arquivos salvos com sucesso!\n";
}

void carregarDados(Tutor vetT[], Animal vetA[]){
    ifstream arqTutor("vetorTutor.bin", ios::binary);
    ifstream arqAnimal("vetorAnimal.bin", ios::binary);

    if(!arqTutor || !arqAnimal){
        cout << "Arquivos ainda nao existem. Salve antes de carregar.\n";
        return;
    }


    arqTutor.read((char*)&posTutor, sizeof(int));
    arqTutor.read((char*)&idTutor, sizeof(int));
    arqTutor.read((char*)vetT, sizeof(Tutor) * posTutor);

    arqAnimal.read((char*)&posA, sizeof(int));
    arqAnimal.read((char*)&codAnimal, sizeof(int));
    arqAnimal.read((char*)vetA, sizeof(Animal) * posA);

    cout << "Arquivos carregados com sucesso!\n";
}
int main (){
    Tutor eTutor;
    Tutor vetorTutor[N];

    Animal eAnimal;
    Animal vetorAnimal[A];

    int opcao;

    mostrarMenu();
    cin >> opcao;

    while(opcao != 9){
        switch(opcao){
            case 1:
                cadastrar(&eTutor);
                adicionarTutor(vetorTutor, eTutor);
                break;

            case 2:
                mostrar(vetorTutor);
                break;

            case 3:
                cadastrarA(&eAnimal, vetorTutor);
                adicionarAnimal(vetorAnimal, eAnimal);
                break;

            case 4:
                mostrarA(vetorAnimal);
                break;

            case 5:
                cout << "Digite o ID do tutor: ";
                int idT;
                cin >> idT;
                buscarAnimais(idT, vetorAnimal);
                break;

            case 6:
                relatorio(vetorTutor);
                break;

            case 7:
                salvarDados(vetorTutor, vetorAnimal);
                break;

            case 8:
                carregarDados(vetorTutor, vetorAnimal);
                break;

            default:
                cout << "Opcao invalida.\n";
        }

        mostrarMenu();
        cin >> opcao;
    }

    return 0;
}
