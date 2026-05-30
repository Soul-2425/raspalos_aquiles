#include <iostream>
#include <string>


using namespace std;

// =========================================================================
// CONSTANTES GLOBALES XD AQUILES RASPALOS A TODOS
// =========================================================================

const int TOTAL_OBRAS = 25; 
const int MAX_FASES = 8;

// =========================================================================
// PUNTO A: DECLARAR LAS ESTRUCTURAS NECESARIAS

// Estructura para manejar la fecha
struct Fecha {
    int dia;
    int mes;
    int anio;
};

// Estructura para manejar cada frente de trabajo (fase)
struct Fase {
    string nombreFase;
    int obrerosFijos;
    int obrerosContratados;
    float costoMateriales; // En Unidades Tributarias (UT)
};

// Estructura principal para la Obra
struct Obra {
    string codigoProyecto;
    string nombreIngeniero;
    Fecha fechaInicio;
    
    int cantidadFases; // Para saber cuantas fases reales tiene (maximo 8)
    Fase fases[MAX_FASES]; // Arreglo de estructuras anidado usando la constante
};









// =========================================================================
// PUNTO B: FUNCION PARA CALCULAR COSTOS Y PORCENTAJES. AQUI DIOS SABRA COMO HACERLO COMO FUNCIONA, POR QUE YO NO ENTENDI EL EJERCICIO

void calcularCostosYPorcentajes(Obra proyectos[], int cantObras) {
    float costoTotalEmpresa = 0;
    
    // 1. Primer recorrido: Sumar absolutamente todos los costos de la empresa
    for (int i = 0; i < cantObras; i++) {
        for (int j = 0; j < proyectos[i].cantidadFases; j++) {
            costoTotalEmpresa = costoTotalEmpresa + proyectos[i].fases[j].costoMateriales;
        }
    }
    
    cout << "\n=== COSTOS POR OBRA Y PORCENTAJE ===" << endl;
    if (costoTotalEmpresa == 0) {
        cout << "No hay costos registrados en la empresa." << endl;
        return; // Salimos de la funcion para evitar dividir entre cero XD
    }

    // 2. Segundo recorrido: Calcular el costo individual y sacar porcentaje
    for (int i = 0; i < cantObras; i++) {
        float costoEstaObra = 0;
        
        // Sumamos las fases de ESTA obra en especifico
        for (int j = 0; j < proyectos[i].cantidadFases; j++) {
            costoEstaObra = costoEstaObra + proyectos[i].fases[j].costoMateriales;
        }
        
        // Calculo de porcentaje
        float porcentaje = (costoEstaObra / costoTotalEmpresa) * 100;
        
        cout << "Obra: " << proyectos[i].codigoProyecto 
             << " | Costo de Materiales: " << costoEstaObra << " UT"
             << " | Representa el: " << porcentaje << "% del total de la empresa." << endl;
    }
}








// =========================================================================
// PUNTO C: FUNCION PARA MOSTRAR FASES CON MAYOR/MENOR PERSONAL CONTRATADO

void analizarPersonalPorCodigo(Obra proyectos[], int cantObras, string codBuscado) {
    bool encontrada = false;

    for (int i = 0; i < cantObras; i++) {
        if (proyectos[i].codigoProyecto == codBuscado) {
            encontrada = true;
            
            if (proyectos[i].cantidadFases == 0) {
                cout << "La obra fue encontrada pero no tiene fases registradas." << endl;
                break;
            }

            // Variables para el algoritmo de maximos y minimos
            int maxContratados = -1;
            int minContratados = 9999999; 
            int indiceFaseMax = 0;
            int indiceFaseMin = 0;

            for (int j = 0; j < proyectos[i].cantidadFases; j++) {
                int contratadosActual = proyectos[i].fases[j].obrerosContratados;

                if (contratadosActual > maxContratados) {
                    maxContratados = contratadosActual;
                    indiceFaseMax = j;
                }
                if (contratadosActual < minContratados) {
                    minContratados = contratadosActual;
                    indiceFaseMin = j;
                }
            }

            cout << "\n=== ANALISIS DE PERSONAL DE LA OBRA " << codBuscado << " ===" << endl;
            
            int totalObrerosMax = proyectos[i].fases[indiceFaseMax].obrerosFijos + proyectos[i].fases[indiceFaseMax].obrerosContratados;
            cout << "Fase con MAYOR personal contratado: " << proyectos[i].fases[indiceFaseMax].nombreFase 
                 << " | Cantidad TOTAL de obreros en la fase: " << totalObrerosMax << endl;

            int totalObrerosMin = proyectos[i].fases[indiceFaseMin].obrerosFijos + proyectos[i].fases[indiceFaseMin].obrerosContratados;
            cout << "Fase con MENOR personal contratado: " << proyectos[i].fases[indiceFaseMin].nombreFase 
                 << " | Cantidad TOTAL de obreros en la fase: " << totalObrerosMin << endl;
                 
            break; 
        }
    }

    if (!encontrada) {
        cout << "\nError: No se encontro ninguna obra con el codigo " << codBuscado << endl;
    }
}

// Dios as que entienda lo que yo mismo hice anteriormente, ni gemini XD me entendio lo que acabo de hacer








// =========================================================================
// PUNTO D: FUNCION PARA OBRA DEL 1ER TRIMESTRE CON MAYOR COSTO



void mayorCostoPrimerTrimestre(Obra proyectos[], int cantObras) {
    float maxCostoQ1 = -1;
    string codigoObraMax = "";
    bool hayObrasEnQ1 = false;

    for (int i = 0; i < cantObras; i++) {
        // Filtro del primer trimestre
        if (proyectos[i].fechaInicio.mes >= 1 && proyectos[i].fechaInicio.mes <= 3) {
            hayObrasEnQ1 = true;
            
            float costoActual = 0;
            for (int j = 0; j < proyectos[i].cantidadFases; j++) {
                costoActual = costoActual + proyectos[i].fases[j].costoMateriales;
            }

            if (costoActual > maxCostoQ1) {
                maxCostoQ1 = costoActual;
                codigoObraMax = proyectos[i].codigoProyecto;
            }
        }
    }

    cout << "\n=== OBRA DEL PRIMER TRIMESTRE CON MAYOR COSTO ===" << endl;
    if (hayObrasEnQ1) {
        cout << "La obra con codigo [" << codigoObraMax << "] inicio en el primer trimestre" << endl;
        cout << "y tiene el MAYOR costo de materiales asignado: " << maxCostoQ1 << " UT" << endl;
    } else {
        cout << "No hay obras registradas que hayan iniciado en el primer trimestre." << endl;
    }
}

// =========================================================================
// FUNCION MAIN
// =========================================================================
int main() {
    Obra arregloObras[TOTAL_OBRAS];

    cout << "=== SISTEMA DE REGISTRO CIVILES ASOCIADOS ===" << endl;
    cout << "Por favor ingrese los datos de las " << TOTAL_OBRAS << " obras:" << endl;

    for (int i = 0; i < TOTAL_OBRAS; i++) {
        cout << "\n--- DATOS DE LA OBRA " << (i + 1) << " ---" << endl;
        
        cout << "Codigo del Proyecto: ";
        getline(cin, arregloObras[i].codigoProyecto);
        
        cout << "Nombre del Ingeniero Residente: ";
        getline(cin, arregloObras[i].nombreIngeniero);
        
        cout << "Fecha Inicio (Dia): ";
        cin >> arregloObras[i].fechaInicio.dia;
        cout << "Fecha Inicio (Mes 1-12): ";
        cin >> arregloObras[i].fechaInicio.mes;
        cout << "Fecha Inicio (Anio): ";
        cin >> arregloObras[i].fechaInicio.anio;
        
        do {
            cout << "Cantidad de fases de esta obra (Maximo " << MAX_FASES << "): ";
            cin >> arregloObras[i].cantidadFases;
            if (arregloObras[i].cantidadFases < 0 || arregloObras[i].cantidadFases > MAX_FASES) {
                cout << "Error. Ingrese un valor entre 0 y " << MAX_FASES << endl;
            }
        } while (arregloObras[i].cantidadFases < 0 || arregloObras[i].cantidadFases > MAX_FASES);
        
        cin.ignore(); 

        for (int j = 0; j < arregloObras[i].cantidadFases; j++) {
            cout << "\n   > Fase " << (j + 1) << " de la Obra " << (i + 1) << endl;
            cout << "   Nombre de la fase: ";
            getline(cin, arregloObras[i].fases[j].nombreFase);
            
            cout << "   Cantidad de obreros fijos: ";
            cin >> arregloObras[i].fases[j].obrerosFijos;
            
            cout << "   Cantidad de obreros contratados: ";
            cin >> arregloObras[i].fases[j].obrerosContratados;
            
            cout << "   Costo estimado de materiales (UT): ";
            cin >> arregloObras[i].fases[j].costoMateriales;
            
            cin.ignore(); 
        }
    }

    calcularCostosYPorcentajes(arregloObras, TOTAL_OBRAS);
    
    string codigoBuscar;
    cout << "\nIngrese el Codigo de Proyecto para analizar su personal contratado (PUNTO C): ";
    getline(cin, codigoBuscar);
    analizarPersonalPorCodigo(arregloObras, TOTAL_OBRAS, codigoBuscar);
    
    mayorCostoPrimerTrimestre(arregloObras, TOTAL_OBRAS);

    cout << "\n=== FIN DEL PROGRAMA ===" << endl;
    return 0;
}


// mucha mala vida con los if else, esta cosa no funciona llamen a dios