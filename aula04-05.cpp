#include <iostream>
#include <conio.h>
#include <string.h>
#define MAX_FILA 5 

using namespace std;

struct DADOS_ALUNO{
    int CodAluno;
    char Nome[100];
    char Turma;
    bool Removido; 
};

// PROTOTIPOS
bool Enfileirar(DADOS_ALUNO Fila[], int CodAluno, char Nome[], char Turma, int &FimFila, int &TotalFila);
bool Exibir(DADOS_ALUNO Fila[], int IniFila, int TotalFila);
bool Desenfileirar(DADOS_ALUNO Fila[], int &IniFila, int &TotalFila);
bool PesquisaAlunosSequencial(DADOS_ALUNO Alunos[], int CodAluno, int Posicao, DADOS_ALUNO &AlunoPesq);
bool PesquisaBinaria (DADOS_ALUNO Alunos[], int CodAluno,int pos,DADOS_ALUNO &AlunoPesq);

// MAIN
int main(){

    DADOS_ALUNO FilaAlunos[MAX_FILA];
    DADOS_ALUNO AlunoPesq;

    int IniFila = 0;
    int TotalFila = 0; 
    int FimFila = 0; 

    bool Ret; 
    int CodAluno, opcao; 
    char Nome[100], Turma;

  a
    for(int i = 0; i < MAX_FILA; i++){
        FilaAlunos[i].Removido = true;
        FilaAlunos[i].CodAluno = 0;
        strcpy(FilaAlunos[i].Nome, "");
        FilaAlunos[i].Turma = ' ';
    }

    do{
        cout << "\n1 - Enfileirar";
        cout << "\n2 - Exibir";
        cout << "\n3 - Desenfileirar";
        cout << "\n4 - Pesquisa Sequencial";
        cout << "\n5 - Pesquisa Binaria";
        cout << "\n6 - Sair";
        cout << "\nOpcao: ";
        cin >> opcao;

        switch(opcao){

        case 1:
            cout << "Codigo: ";
            cin >> CodAluno;
            cout << "Nome: ";
            cin >> Nome;
            cout << "Turma (A/B): ";
            cin >> Turma;

            Ret = Enfileirar(FilaAlunos, CodAluno, Nome, Turma, FimFila, TotalFila);

            if(Ret) cout << "Inserido!\n";
            break;

        case 2:
            Exibir(FilaAlunos, IniFila, TotalFila);
            break;

        case 3:
            Desenfileirar(FilaAlunos, IniFila, TotalFila);
            break;

        case 4:{
            int cod;
            cout << "Codigo: ";
            cin >> cod;

            Ret = PesquisaAlunosSequencial(FilaAlunos, cod, MAX_FILA, AlunoPesq);

            if(Ret){
                cout << "\nEncontrado:";
                cout << "\nCod: " << AlunoPesq.CodAluno;
                cout << "\nNome: " << AlunoPesq.Nome;
                cout << "\nTurma: " << AlunoPesq.Turma;
            } else {
                cout << "\nNao encontrado";
            }
            break;
        }

        case 5:{
            int cod;
            cout << "Codigo: ";
            cin >> cod;

            Ret = PesquisaBinaria(FilaAlunos, cod, MAX_FILA, AlunoPesq);

            if(Ret){
                cout << "\nEncontrado:";
                cout << "\nCod: " << AlunoPesq.CodAluno;
                cout << "\nNome: " << AlunoPesq.Nome;
                cout << "\nTurma: " << AlunoPesq.Turma;
            } else {
                cout << "\nNao encontrado";
            }
            break;
        }

        }

    }while(opcao != 6);

    getch();
}

// ENFILEIRAR
bool Enfileirar(DADOS_ALUNO Fila[], int CodAluno, char Nome[], char Turma, int &FimFila, int &TotalFila){

    if (TotalFila == MAX_FILA){
        cout << "Fila cheia\n";
        return false;
    }

    Fila[FimFila].CodAluno = CodAluno;
    strcpy(Fila[FimFila].Nome, Nome);
    Fila[FimFila].Turma = Turma;
    Fila[FimFila].Removido = false;

    FimFila = (FimFila + 1) % MAX_FILA;
    TotalFila++;

    return true;
}

// EXIBIR 
bool Exibir(DADOS_ALUNO Fila[], int IniFila, int TotalFila){

    if (TotalFila == 0){
        cout << "Fila vazia\n";
        return false;
    }

    int i = IniFila;

    for(int cont = 0; cont < TotalFila; cont++){

        cout << "\nCod: " << Fila[i].CodAluno;
        cout << "\nNome: " << Fila[i].Nome;
        cout << "\nTurma: " << Fila[i].Turma << endl;

        i = (i + 1) % MAX_FILA;
    }

    return true;
}

// DESENFILEIRAR
bool Desenfileirar(DADOS_ALUNO Fila[], int &IniFila, int &TotalFila){

    if (TotalFila == 0){
        cout << "Fila vazia\n";
        return false;
    }

    Fila[IniFila].Removido = true;

    IniFila = (IniFila + 1) % MAX_FILA;
    TotalFila--;

    cout << "Removido!\n";
    return true;
}

// PESQUISA SEQUENCIAL
bool PesquisaAlunosSequencial(DADOS_ALUNO Alunos[], int CodAluno, int Posicao, DADOS_ALUNO &AlunoPesq){
    for(int i=0;i<Posicao;i++){
        if(!Alunos[i].Removido && Alunos[i].CodAluno == CodAluno){
            AlunoPesq = Alunos[i];
            return true;
        }
    }
    return false;
}

// PESQUISA BINARIA
bool PesquisaBinaria (DADOS_ALUNO Alunos[], int CodAluno,int pos,DADOS_ALUNO &AlunoPesq){

    int inf = 0, sup = pos - 1, meio;

    while(inf <= sup){
        meio = (inf + sup)/2;

        if(!Alunos[meio].Removido && Alunos[meio].CodAluno == CodAluno){
            AlunoPesq = Alunos[meio];
            return true;
        }

        if(CodAluno < Alunos[meio].CodAluno)
            sup = meio - 1;
        else
            inf = meio + 1;
    }

    return false;
}
