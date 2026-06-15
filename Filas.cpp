#include <iostream>

using namespace std;


struct NoFila
{
    int senha;
    NoFila* prox;
};

struct Fila
{
    NoFila* inicio;
    NoFila* fim;
};

void inicializarFila(Fila& f)
{
    f.inicio = NULL;
    f.fim = NULL;
}

bool filaVazia(Fila f)
{
    return f.inicio == NULL;
}

void enfileirar(Fila& f, int senha)
{
    NoFila* novo = new NoFila;

    novo->senha = senha;
    novo->prox = NULL;

    if (filaVazia(f))
    {
        f.inicio = novo;
        f.fim = novo;
    }
    else
    {
        f.fim->prox = novo;
        f.fim = novo;
    }
}

int desenfileirar(Fila& f)
{
    if (filaVazia(f))
        return -1;

    NoFila* aux = f.inicio;

    int senha = aux->senha;

    f.inicio = f.inicio->prox;

    if (f.inicio == NULL)
        f.fim = NULL;

    delete aux;

    return senha;
}

int contarFila(Fila f)
{
    int cont = 0;

    NoFila* aux = f.inicio;

    while (aux != NULL)
    {
        cont++;
        aux = aux->prox;
    }

    return cont;
}


struct Guiche
{
    int id;
    Fila senhasAtendidas;
    Guiche* prox;
};

Guiche* localizarGuiche(Guiche* lista, int id)
{
    Guiche* aux = lista;

    while (aux != NULL)
    {
        if (aux->id == id)
            return aux;

        aux = aux->prox;
    }

    return NULL;
}

void abrirGuiche(Guiche*& lista, int id)
{
    if (localizarGuiche(lista, id) != NULL)
    {
        cout << "Guiche ja existe!\n";
        return;
    }

    Guiche* novo = new Guiche;

    novo->id = id;
    inicializarFila(novo->senhasAtendidas);

    novo->prox = lista;
    lista = novo;

    cout << "Guiche aberto!\n";
}

int contarGuiches(Guiche* lista)
{
    int cont = 0;

    while (lista != NULL)
    {
        cont++;
        lista = lista->prox;
    }

    return cont;
}


int main()
{
    Fila senhasGeradas;
    inicializarFila(senhasGeradas);

    Guiche* listaGuiches = NULL;

    int proximaSenha = 1;
    int totalAtendidas = 0;

    int opcao;

    do
    {
        cout << "\n=========================\n";
        cout << "Senhas aguardando: "
            << contarFila(senhasGeradas) << endl;

        cout << "Guiches abertos: "
            << contarGuiches(listaGuiches) << endl;

        cout << "\n0 - Sair\n";
        cout << "1 - Gerar senha\n";
        cout << "2 - Abrir guiche\n";
        cout << "3 - Realizar atendimento\n";
        cout << "4 - Listar senhas atendidas\n";

        cout << "Opcao: ";
        cin >> opcao;

        switch (opcao)
        {
        case 1:
        {
            enfileirar(senhasGeradas, proximaSenha);

            cout << "Senha "
                << proximaSenha
                << " gerada.\n";

            proximaSenha++;
            break;
        }

        case 2:
        {
            int id;

            cout << "ID do guiche: ";
            cin >> id;

            abrirGuiche(listaGuiches, id);

            break;
        }

        case 3:
        {
            if (filaVazia(senhasGeradas))
            {
                cout << "Nao ha senhas aguardando.\n";
                break;
            }

            int id;

            cout << "ID do guiche: ";
            cin >> id;

            Guiche* g =
                localizarGuiche(listaGuiches, id);

            if (g == NULL)
            {
                cout << "Guiche nao encontrado.\n";
                break;
            }

            int senha =
                desenfileirar(senhasGeradas);

            enfileirar(
                g->senhasAtendidas,
                senha
            );

            totalAtendidas++;

            cout << "Guiche "
                << id
                << " atendeu senha "
                << senha
                << endl;

            break;
        }

        case 4:
        {
            int id;

            cout << "ID do guiche: ";
            cin >> id;

            Guiche* g =
                localizarGuiche(listaGuiches, id);

            if (g == NULL)
            {
                cout << "Guiche nao encontrado.\n";
                break;
            }

            NoFila* aux =
                g->senhasAtendidas.inicio;

            cout << "\nSenhas atendidas:\n";

            while (aux != NULL)
            {
                cout << aux->senha << endl;
                aux = aux->prox;
            }

            break;
        }

        case 0:
        {
            if (!filaVazia(senhasGeradas))
            {
                cout << "Ainda existem senhas aguardando atendimento!\n";
                opcao = -1;
            }

            break;
        }
        }

    } while (opcao != 0);

    cout << "\nTotal de senhas atendidas: "
        << totalAtendidas
        << endl;

    return 0;
}