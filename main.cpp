#include <bits/stdc++.h>

using namespace std;

const int MAX = 1000;

void areasHistograma(int histograma[], int m, vector<tuple<int,int,int>> &tamanhoComodos)
{
    stack<int> pilha;
    int aux;
    int i;
    int area, comprimento, largura;

    for(i = 0; i < m;) //Para cada barra
    {
        if(pilha.empty() || histograma[pilha.top()] <= histograma[i]) //Se a barra é maior do que a barra no topo da pilha
            pilha.push(i++); //Adicionamos ela a pilha
        
        else //Se o valor não é maior
        {
            aux = pilha.top(); //Valor no topo da pilha
            pilha.pop(); //Retira o valor no topo da pilha

            if(histograma[aux] != 0)
            {
                if(pilha.empty())
                {
                    area = histograma[aux] * i; //A área do retângulo com histograma[aux] como a menor barra(comprimento) e i como a largura
                    comprimento = histograma[aux];
                    largura = i;
                }
                else
                {
                    area = histograma[aux] * (i - pilha.top() - 1); //A área do retângulo com histograma[aux] como a menor barra(comprimento) e i - o indice antecessor de aux como largura
                    comprimento = histograma[aux];
                    largura = (i - pilha.top() - 1);
                }
                tamanhoComodos.push_back(make_tuple(-1 * area, comprimento, largura)); //Adiciona a nova area no vetor de tamanho
            }
        }
    }

    while(!pilha.empty()) //Até a pilha ficar vazia
    {
        aux = pilha.top();
        pilha.pop();

        if(histograma[aux] != 0)
        {
            if(pilha.empty()) //Se a pilha está vazia
            {
                area = histograma[aux] * i; //A área do retângulo com histograma[aux] como a menor barra(comprimento) e i como a largura 
                comprimento = histograma[aux];
                largura = i;
            }
            else
            {
                area = histograma[aux] * (i - pilha.top() - 1); //A área do retângulo com histograma[aux] como a menor barra(comprimento) e i - o indice antecessor de aux como largura 
                comprimento = histograma[aux];
                largura = (i - pilha.top() - 1);
            }
            tamanhoComodos.push_back(make_tuple(-1 * area, comprimento, largura)); //Adiciona a nova area no vetor de tamanho
        }              
    }
};

tuple<int,int,int> encotrarMaiorMesa(int n, int m, int k, vector<tuple<int,int,int>> &tamanhoComodos, vector<tuple<int,int,int>> &mesas)
{
    tuple<int,int,int> maiorMesa = make_tuple(0, 0, 0);

    sort(mesas.begin(), mesas.end()); //Ordenando as mesas de maior para menor area
    sort(tamanhoComodos.begin(), tamanhoComodos.end()); //Ordenando as areas dos comodos de maior para menor

    int areaMesa;
    int cMesa;
    int lMesa;

    for(int i = 0; i < k; i++) //Para todas as mesas
    {
        areaMesa = get<0>(mesas[i]) * (-1);
        cMesa = get<1>(mesas[i]);
        lMesa = get<2>(mesas[i]);

        if(areaMesa >= get<0>(maiorMesa)) //Se a area da mesa não é menor do que a que já escolhemos
        {
            for(int j = 0; j < n*m; j++) //Para cada area encontrada na casa
            {
                int areaComodo = get<0>(tamanhoComodos[j]) * (-1);
                int cComodo = get<1>(tamanhoComodos[j]);
                int lComodo = get<2>(tamanhoComodos[j]);

                if(areaMesa <= areaComodo && areaMesa != get<0>(maiorMesa)) //Se a mesa cabe na area e é diferente da maior mesa que já encontramos
                {
                    if((cMesa <= cComodo && lMesa <= lComodo) || (lMesa <= cComodo && cMesa <= lComodo)) //Se cabe dentro das dimensoes com a mesa normal ou rotacionada 45graus
                    {
                        //Encontramos uma maior mesa que cabe na casa, ent atualizamos o valor
                        get<0>(maiorMesa) = areaMesa;
                        get<1>(maiorMesa) = cMesa;
                        get<2>(maiorMesa) = lMesa;
                    }
                }
                else 
                {
                    if(areaMesa == get<0>(maiorMesa) && areaMesa <= areaComodo) //Se temos uma mesa com a mesma área
                    {
                        if(get<2>(maiorMesa) < lMesa) //Usa a largura como condição de desempate
                        {
                            if((cMesa <= cComodo && lMesa <= lComodo) || (lMesa <= cComodo && cMesa <= lComodo))
                            {
                                get<0>(maiorMesa) = areaMesa;
                                get<1>(maiorMesa) = cMesa;
                                get<2>(maiorMesa) = lMesa;
                            }
                        }
                    }
                    else
                    {
                        break;
                    }
                }
            }
        }
    }
    
    return maiorMesa; //Retorna a maior mesa encontrada
}

int main()
{
    int n,m,k; //Linhas, colunas e número de mesas
    vector<tuple<int,int,int>> mesas; //Vetor de mesas com area, comprimento e largura
    vector<tuple<int,int,int>> tamanhoComodos; //Vetor de areas na casa com area, comprimento e largura

    cin >> n >> m;

    int histograma[m];
    char aux;

    for(int i = 0; i < n; i++) //Para cada linha
    {
        for(int j = 0; j < m; j++) //Cada coluna é a barra de um histograma
        {
            cin >> aux;

            if(aux == '#') //Caso for um obstáculo
            {
                histograma[j] = 0; //O valor é zerado
            }
            else //Se for um espaço vazio
            {
                histograma[j] = histograma[j] + 1; //Soma um no valor da linha de cima
            }  
        }
        areasHistograma(histograma, m, tamanhoComodos); //Calcula as areas encotradas nesse histograma
    }

    cin >> k;

    int c, l;

    for(int i = 0; i < k; i++) //Para cada mesa
    {
        cin >> c >> l;
        mesas.push_back(make_tuple(-1*c*l, c, l)); //Adiciona no vetor a area, compimento e largura 
    }

    tuple<int,int,int> mesa = encotrarMaiorMesa(n, m ,k, tamanhoComodos, mesas); //Retorna a maior mesa que cabe na casa

    cout << get<1>(mesa) << " " << get<2>(mesa) << endl; //Imprime a saida

    return 0;
}