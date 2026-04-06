#include <iostream>
#include <fstream>
#include <string>

// Librerias para funcionar la app

#include <vector>    //listas temporales
#include <algorithm> // aletorio
#include <random>    //aleatorio
#include <ctime>     // hora actual

// incluir archivos
#include "include/Carta.h"
#include "include/PilasColas.h"
#include "include/Reglas.h"

using namespace std;

bool existeArchivo(string nombre)
{
    ifstream archivo(nombre);
    return archivo.good();
}

Carta *CrearCartas(string linea)
{
    Carta *nueva = new Carta();
    nueva->codigo = linea;
    nueva->siguiente = nullptr;

    nueva->palo = linea.substr(linea.length() - 1);

    string valorActual = linea.substr(0, linea.length() - 1);

    if (valorActual == "A")
        nueva->valor = 1;
    else if (valorActual == "J")
        nueva->valor = 11;
    else if (valorActual == "Q")
        nueva->valor = 12;
    else if (valorActual == "K")
        nueva->valor = 13;
    else
    {
        nueva->valor = stoi(valorActual);
    }

    return nueva;
}

int main()
{

    cout << "***********************************" << endl;
    cout << " BIENVENIDO AL JUEGO DEL SOLITARIO " << endl;
    cout << "***********************************" << endl;

    string urlArchivo = "config/juego_";
    string nombreArchivo;
    int contador = 1;

    while (true)
    {
        nombreArchivo = urlArchivo + to_string(contador) + ".txt";

        if (!existeArchivo(nombreArchivo))
            break;

        contador++;
    }

    cout << "Guardando la sesion de este juego No. " << contador << endl;

    // aca es donde se creara todas las cartas a cargarse
    string palos[] = {"E", "C"};
    string valores[] = {"A", "2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K"};
    vector<string> mazoTemporal;

    for (int i = 0; i < 2; i++)
    {
        for (int j = 0; j < 13; j++)
        {
            mazoTemporal.push_back(valores[j] + palos[i]);
        }
    }

    auto aleatorio = time(0);
    default_random_engine motor(aleatorio);
    shuffle(mazoTemporal.begin(), mazoTemporal.end(), motor);

    ofstream nuevoArchivo(nombreArchivo);

    if (nuevoArchivo.is_open())
    {
        for (int i = 0; i < mazoTemporal.size(); i++)
        {
            nuevoArchivo << mazoTemporal[i] << endl;
        }

        nuevoArchivo.close();
        cout << "Cartas cargadas correctamente, Listo para Iniciar el juego" << endl;
    }
    else
    {
        cout << "Ocurrio un erro al tratar de abrir el archivo .txt" << endl;
        return 1;
    }

    Carta *FrenteDelMazo = nullptr;
    Carta *finalDelMazo = nullptr;

    ifstream archivoLectura(nombreArchivo);
    string lineaTexto;

    if (archivoLectura.is_open())
    {
        cout << "\n CARGANDO EL MAZO DE CARTAS" << endl;

        while (getline(archivoLectura, lineaTexto))
        {
            if (lineaTexto.empty())
                continue;

            Carta *cartaTemporal = CrearCartas(lineaTexto);

            CartaAlFinal(FrenteDelMazo, finalDelMazo, cartaTemporal);
        }

        archivoLectura.close();
        cout << " Mazo Cargado exitosamente" << endl;
    }

    // SE AGREGA APARA QUE SE REGISTRE TODO EN EL ARCHIVO TXT
    ofstream archivoEscritura(nombreArchivo, ios::app);
    if (archivoEscritura.is_open())
    {

        archivoEscritura << "\n--- COMIENZO DE LA JUGADA ---\n"
                         << endl;

        // --- LÓGICA DE JUEGO AUTOMÁTICA (Según la tarea) ---
        Carta *PilaA = nullptr, *PilaB = nullptr, *Deposito = nullptr;
        int modoA = 1;  // Pila A inicia Ascendente (Imagen 4)
        int modoB = 2;  // Pila B inicia Descendente (Imagen 4)
        int punteo = 2; // Inicia en 2 por las cartas base

        // Reparto base
        apilar(PilaA, QuitarElPrimero(FrenteDelMazo, finalDelMazo));
        apilar(PilaB, QuitarElPrimero(FrenteDelMazo, finalDelMazo));

        cout << "\n==========================================" << endl;
        cout << " CARTAS BASE INICIALES:" << endl;
        cout << " Pila A (ASC): [" << PilaA->codigo << "]" << endl;
        cout << " Pila B (DESC): [" << PilaB->codigo << "]" << endl;
        cout << "==========================================\n"
             << endl;

        archivoEscritura << "\n==========================================" << endl;
        archivoEscritura << " CARTAS BASE INICIALES:" << endl;
        archivoEscritura << " Pila A (ASC): [" << PilaA->codigo << "]" << endl;
        archivoEscritura << " Pila B (DESC): [" << PilaB->codigo << "]" << endl;
        archivoEscritura << "==========================================\n"
             << endl;

        // Contador para evitar bucle infinito si ninguna carta puede colocarse
        int intentosFallidos = 0;
        int cartasEnMazo = 24;

        while (FrenteDelMazo != nullptr && intentosFallidos < cartasEnMazo)
        {
            Carta *cartaEnMano = QuitarElPrimero(FrenteDelMazo, finalDelMazo);
            punteo++;

            cout << "\nANALIZANDO CARTA: [" << cartaEnMano->codigo << "]" << endl;

            // REGLA 4: Si es igual a algun tope, se van al DEPOSITO
            if (cartaEnMano->valor == PilaA->valor)
            {
                cout << "Igual a Pila A -> Al Deposito ambos." << endl;
                apilar(Deposito, cartaEnMano);
                apilar(Deposito, QuitarElPrimero(PilaA, PilaA)); // Saca el tope de A
                intentosFallidos = 0;
            }
            else if (cartaEnMano->valor == PilaB->valor)
            {
                cout << "Igual a Pila B -> Al Deposito ambos." << endl;
                apilar(Deposito, cartaEnMano);
                apilar(Deposito, QuitarElPrimero(PilaB, PilaB)); // Saca el tope de B
                intentosFallidos = 0;
            }
            else
            {
                // Verificar en cuales puede entrar
                bool cabeEnA = (PilaA != nullptr) ? puedeColocarse(cartaEnMano, PilaA, modoA) : true;
                bool cabeEnB = (PilaB != nullptr) ? puedeColocarse(cartaEnMano, PilaB, modoB) : true;

                if (cabeEnA && cabeEnB)
                {

                    // si fuera null ahora el valor es cero
                    int vA = (PilaA != nullptr) ? PilaA->valor : 0;
                    int vB = (PilaB != nullptr) ? PilaB->valor : 0;

                    // REGLA 3: Menor distancia
                    int distA = abs(cartaEnMano->valor - vA);
                    int distB = abs(cartaEnMano->valor - vB);

                    if (distA <= distB)
                        apilar(PilaA, cartaEnMano);
                    else
                        apilar(PilaB, cartaEnMano);

                    intentosFallidos = 0;
                }
                else if (cabeEnA)
                {
                    apilar(PilaA, cartaEnMano);
                    actualizarSentido(PilaA, modoA);
                    intentosFallidos = 0;
                }
                else if (cabeEnB)
                {
                    apilar(PilaB, cartaEnMano);
                    actualizarSentido(PilaB, modoB);
                    intentosFallidos = 0;
                }
                else
                {
                    // REGLA 5: Regresa al final del DECK
                    cout << "No cabe -> Al final del mazo." << endl;
                    CartaAlFinal(FrenteDelMazo, finalDelMazo, cartaEnMano);
                    intentosFallidos++; // Si llegamos a 24 seguidos, el juego para (Regla 6)
                }
            }

            // Mostrar estado actual
            if (PilaA)
                cout << "Tope A: " << PilaA->codigo;
            if (PilaB)
                cout << " | Tope B: " << PilaB->codigo << endl;
        }

        cout << "\n*** JUEGO TERMINADO ***" << endl;
        cout << "Punteo (Cartas extraidas): " << punteo << endl;

        archivoEscritura.close();
    }
    return 0;
}