

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <cstring>
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <limits>


#ifdef __has_include
  #if __has_include(<curl/curl.h>)
    #include <curl/curl.h>
    #define CURL_AVAILABLE 1
  #else
    #define CURL_AVAILABLE 0
  #endif
#else
  #define CURL_AVAILABLE 0
#endif

using namespace std;




namespace Pesos {

    const double ART_OPEN_A1 = 10.0;
    const double ART_A1      =  9.5;
    const double ART_OPEN_A2 =  6.0;
    const double ART_A2      =  5.5;
    const double ART_B       =  3.0;
    const double ART_C       =  2.0;
   
    const double LIBRO_TOP   =  3.7;
    const double LIBRO_A     =  2.3;
   
    const double CAP_LIBRO   =  1.5;
   
    const double SOFTWARE    =  1.0;
    const double PATENTE     =  1.5;
   
    const double PONENCIA    =  0.5;
   
    const double OTRO        =  0.3;
}


struct Producto {
    int    id;
    string tipo;        
    string categoria;   
    string titulo;
    string revista;     
    string autores;
    int    anio;
    string doi_isbn;
    bool   activo;
    double pesoRelativo;

    Producto* siguiente;
};

struct Investigador {
    int    id;
    string nombre;
    string urlCvlac;
    string correo;
    string categoria;   
    bool   activo;

    Producto*      productos;   
    Investigador*  siguiente;
};


struct Grupo {
    int    id;
    string nombre;
    string lider;
    string urlGruplac;
    string categoria;  
    int    anioFundacion;
    bool   activo;

    Investigador* investigadores; 
	Producto*     productos;      
    Grupo*        siguiente;
};


struct ListaGrupos {
    Grupo* cabeza;
    int    total;
};


int contadorGrupos       = 1;
int contadorInvestigadores = 1;
int contadorProductos    = 1;


void limpiarBuffer() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void pausar() {
    cout << "\n  Presione ENTER para continuar...";
    limpiarBuffer();
    cin.get();
}

void encabezado(const string& titulo) {
    cout << "\n";
    cout << "  ╔══════════════════════════════════════════════╗\n";
    cout << "  ║  " << left << setw(44) << titulo << "║\n";
    cout << "  ╚══════════════════════════════════════════════╝\n\n";
}

string leerLinea(const string& prompt) {
    string val;
    cout << "  " << prompt;
    getline(cin, val);
    return val;
}

int leerEntero(const string& prompt) {
    int val;
    cout << "  " << prompt;
    while (!(cin >> val)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "  Valor inválido. " << prompt;
    }
    limpiarBuffer();
    return val;
}

double obtenerPeso(const string& categoria) {
    if (categoria == "ART_OPEN_A1") return Pesos::ART_OPEN_A1;
    if (categoria == "ART_A1")      return Pesos::ART_A1;
    if (categoria == "ART_OPEN_A2") return Pesos::ART_OPEN_A2;
    if (categoria == "ART_A2")      return Pesos::ART_A2;
    if (categoria == "ART_B")       return Pesos::ART_B;
    if (categoria == "ART_C")       return Pesos::ART_C;
    if (categoria == "LIBRO_TOP")   return Pesos::LIBRO_TOP;
    if (categoria == "LIBRO_A")     return Pesos::LIBRO_A;
    if (categoria == "CAP_LIBRO")   return Pesos::CAP_LIBRO;
    if (categoria == "SOFTWARE")    return Pesos::SOFTWARE;
    if (categoria == "PATENTE")     return Pesos::PATENTE;
    if (categoria == "PONENCIA")    return Pesos::PONENCIA;
    return Pesos::OTRO;
}


Producto* crearProducto() {
    //encabezado("NUEVO PRODUCTO DE INVESTIGACIÓN");

    Producto* p = new Producto();
    p->id        = contadorProductos++;
    p->activo    = true;
    p->siguiente = nullptr;

    p->titulo   = leerLinea("Título del producto  : ");
    p->autores  = leerLinea("Autores              : ");
    p->anio     = leerEntero("Año de publicación  : ");
    p->doi_isbn = leerLinea("DOI / ISBN / URL     : ");
    p->revista  = leerLinea("Revista / Evento     : ");

    cout << "\n  Tipos: ARTICULO | LIBRO | CAPITULO | SOFTWARE | PATENTE | PONENCIA | OTRO\n";
    p->tipo = leerLinea("Tipo de producto     : ");

    cout << "\n  Categorías disponibles:\n";
    cout << "    Artículos : ART_OPEN_A1(10) | ART_A1(9.5) | ART_OPEN_A2(6) | ART_A2(5.5) | ART_B(3) | ART_C(2)\n";
    cout << "    Libros    : LIBRO_TOP(3.7) | LIBRO_A(2.3)\n";
    cout << "    Otros     : CAP_LIBRO(1.5) | PATENTE(1.5) | SOFTWARE(1.0) | PONENCIA(0.5) | OTRO(0.3)\n";
    p->categoria    = leerLinea("Categoría            : ");
    p->pesoRelativo = obtenerPeso(p->categoria);

    cout << "\n  ✔ Producto registrado con peso relativo: " << p->pesoRelativo << "\n";
    return p;
}

void insertarProducto(Producto*& lista, Producto* nuevo) {
    nuevo->siguiente = lista;
    lista = nuevo;
}

void listarProductos(Producto* lista, int anioDesde = 0) {
    if (!lista) {
        cout << "  (Sin productos registrados)\n";
        return;
    }
    cout << "\n  " << left
         << setw(4)  << "ID"
         << setw(40) << "Título"
         << setw(14) << "Categoría"
         << setw(6)  << "Año"
         << setw(8)  << "Peso"
         << "Estado\n";
    cout << "  " << string(80, '-') << "\n";

    Producto* actual = lista;
    while (actual) {
        if (actual->activo && (anioDesde == 0 || actual->anio >= anioDesde)) {
            cout << "  "
                 << setw(4)  << actual->id
                 << setw(40) << actual->titulo.substr(0, 38)
                 << setw(14) << actual->categoria
                 << setw(6)  << actual->anio
                 << setw(8)  << fixed << setprecision(1) << actual->pesoRelativo
                 << (actual->activo ? "Activo" : "Inactivo") << "\n";
        }
        actual = actual->siguiente;
    }
}

Producto* buscarProducto(Producto* lista, int id) {
    while (lista) {
        if (lista->id == id) return lista;
        lista = lista->siguiente;
    }
    return nullptr;
}

void eliminarProducto(Producto*& lista, int id) {
    Producto* actual = lista;
    Producto* anterior = nullptr;
    while (actual) {
        if (actual->id == id) {
            if (anterior) anterior->siguiente = actual->siguiente;
            else lista = actual->siguiente;
            delete actual;
            cout << "  ✔ Producto eliminado.\n";
            return;
        }
        anterior = actual;
        actual = actual->siguiente;
    }
    cout << "  ✘ Producto no encontrado.\n";
}

void desactivarProducto(Producto* lista, int id) {
    Producto* p = buscarProducto(lista, id);
    if (p) { p->activo = false; cout << "  ✔ Producto desactivado.\n"; }
    else   cout << "  ✘ Producto no encontrado.\n";
}

void modificarProducto(Producto* lista, int id) {
    Producto* p = buscarProducto(lista, id);
    if (!p) { cout << "  ✘ Producto no encontrado.\n"; return; }

    encabezado("MODIFICAR PRODUCTO");
    cout << "  (ENTER para conservar valor actual)\n\n";

    string tmp;
    tmp = leerLinea("Título [" + p->titulo + "]: ");
    if (!tmp.empty()) p->titulo = tmp;

    tmp = leerLinea("Autores [" + p->autores + "]: ");
    if (!tmp.empty()) p->autores = tmp;

    tmp = leerLinea("DOI/ISBN [" + p->doi_isbn + "]: ");
    if (!tmp.empty()) p->doi_isbn = tmp;

    tmp = leerLinea("Categoría [" + p->categoria + "]: ");
    if (!tmp.empty()) {
        p->categoria    = tmp;
        p->pesoRelativo = obtenerPeso(tmp);
    }

    cout << "  ✔ Producto actualizado.\n";
}


double calcularIndicador(Producto* lista, int anioDesde = 0) {
    double ncTop = 0, ncA = 0, ncB = 0;
    double ap = 0, dpc = 0, frA = 0, frB = 0, cohe = 0, coop = 0;

    Producto* actual = lista;
    while (actual) {
        if (!actual->activo) { actual = actual->siguiente; continue; }
        if (anioDesde > 0 && actual->anio < anioDesde) { actual = actual->siguiente; continue; }

        string cat = actual->categoria;
        if (cat == "ART_OPEN_A1" || cat == "ART_A1") ncTop += actual->pesoRelativo;
        else if (cat == "ART_OPEN_A2" || cat == "ART_A2") ncA += actual->pesoRelativo;
        else if (cat == "ART_B") ncB += actual->pesoRelativo;
        else if (cat == "LIBRO_TOP") ncTop += actual->pesoRelativo;
        else if (cat == "LIBRO_A")   ncA   += actual->pesoRelativo;
        else if (cat == "CAP_LIBRO") ap    += actual->pesoRelativo;
        else if (cat == "PATENTE")   dpc   += actual->pesoRelativo;
        else if (cat == "SOFTWARE")  frA   += actual->pesoRelativo;
        else if (cat == "PONENCIA")  frB   += actual->pesoRelativo;
        else if (cat == "OTRO")      coop  += actual->pesoRelativo;

        actual = actual->siguiente;
    }


    return 3.7*ncTop + 2.3*ncA + 0.4*ncB + 1.5*ap + 0.5*dpc + 1.0*frA + 0.2*frB + 0.1*cohe + 0.3*coop;
}

void mostrarIndicador(const string& nombre, Producto* lista) {
    // encabezado("INDICADOR DE PRODUCCIÓN CIENTÍFICA");
    cout << "  Entidad : " << nombre << "\n";

    int anio;
    cout << "  Filtrar por año (0 = todos los años): ";
    cin >> anio; limpiarBuffer();

    int anioDesde = 0;
    if (anio > 0) {
        int hoy = 2026;
        anioDesde = hoy - anio;
        cout << "  Rango   : " << anioDesde << " - " << hoy << "\n";
    }

    double ind = calcularIndicador(lista, anioDesde);
    cout << "\n  ┌─────────────────────────────────────────┐\n";
    cout << "  │  Indicador de Producción Científica     │\n";
    cout << "  │                                         │\n";
    cout << "  │    IPC = " << fixed << setprecision(4) << setw(10) << ind;
    cout << "                    │\n";
    cout << "  └─────────────────────────────────────────┘\n";
}



Investigador* crearInvestigador() {
   // encabezado("NUEVO INVESTIGADOR");

    Investigador* inv = new Investigador();
    inv->id          = contadorInvestigadores++;
    inv->activo      = true;
    inv->productos   = nullptr;
    inv->siguiente   = nullptr;

    inv->nombre    = leerLinea("Nombre completo : ");
    inv->correo    = leerLinea("Correo          : ");
    inv->urlCvlac  = leerLinea("URL CvLAC       : ");
    cout << "  Categoría (JUNIOR | ASOCIADO | SENIOR | EMERITO): ";
    inv->categoria = leerLinea("");

    cout << "  ✔ Investigador registrado con ID " << inv->id << "\n";
    return inv;
}

void insertarInvestigador(Investigador*& lista, Investigador* nuevo) {
    nuevo->siguiente = lista;
    lista = nuevo;
}

void listarInvestigadores(Investigador* lista) {
    if (!lista) { cout << "  (Sin investigadores)\n"; return; }

    cout << "\n  " << left
         << setw(4)  << "ID"
         << setw(30) << "Nombre"
         << setw(12) << "Categoría"
         << "Estado\n";
    cout << "  " << string(60, '-') << "\n";

    while (lista) {
        if (lista->activo)
            cout << "  "
                 << setw(4)  << lista->id
                 << setw(30) << lista->nombre
                 << setw(12) << lista->categoria
                 << "Activo\n";
        lista = lista->siguiente;
    }
}

Investigador* buscarInvestigador(Investigador* lista, int id) {
    while (lista) {
        if (lista->id == id) return lista;
        lista = lista->siguiente;
    }
    return nullptr;
}

void eliminarInvestigador(Investigador*& lista, int id) {
    Investigador* actual = lista;
    Investigador* anterior = nullptr;
    while (actual) {
        if (actual->id == id) {
            if (anterior) anterior->siguiente = actual->siguiente;
            else lista = actual->siguiente;
            delete actual;
            cout << "  ✔ Investigador eliminado.\n";
            return;
        }
        anterior = actual;
        actual   = actual->siguiente;
    }
    cout << "  ✘ Investigador no encontrado.\n";
}

void desactivarInvestigador(Investigador* lista, int id) {
    Investigador* inv = buscarInvestigador(lista, id);
    if (inv) { inv->activo = false; cout << "  ✔ Investigador desactivado.\n"; }
    else      cout << "  ✘ Investigador no encontrado.\n";
}

void modificarInvestigador(Investigador* lista, int id) {
    Investigador* inv = buscarInvestigador(lista, id);
    if (!inv) { cout << "  ✘ Investigador no encontrado.\n"; return; }

    encabezado("MODIFICAR INVESTIGADOR");
    string tmp;
    tmp = leerLinea("Nombre [" + inv->nombre + "]: ");
    if (!tmp.empty()) inv->nombre = tmp;
    tmp = leerLinea("Correo [" + inv->correo + "]: ");
    if (!tmp.empty()) inv->correo = tmp;
    tmp = leerLinea("Categoría [" + inv->categoria + "]: ");
    if (!tmp.empty()) inv->categoria = tmp;
    cout << "  ✔ Investigador actualizado.\n";
}



Grupo* crearGrupo() {
    // encabezado("NUEVO GRUPO DE INVESTIGACIÓN");

    Grupo* g = new Grupo();
    g->id             = contadorGrupos++;
    g->activo         = true;
    g->investigadores = nullptr;
    g->productos      = nullptr;
    g->siguiente      = nullptr;

    g->nombre         = leerLinea("Nombre del grupo      : ");
    g->lider          = leerLinea("Líder del grupo       : ");
    g->urlGruplac     = leerLinea("URL GrupLAC           : ");
    g->anioFundacion  = leerEntero("Año de fundación     : ");
    cout << "  Categoría (A1 | A | B | C | RECONOCIDO): ";
    g->categoria      = leerLinea("");

    cout << "  ✔ Grupo registrado con ID " << g->id << "\n";
    return g;
}

void insertarGrupo(ListaGrupos& lista, Grupo* nuevo) {
    nuevo->siguiente = lista.cabeza;
    lista.cabeza = nuevo;
    lista.total++;
}

void listarGrupos(ListaGrupos& lista) {
    // encabezado("GRUPOS DE INVESTIGACIÓN");
    if (!lista.cabeza) { cout << "  (Sin grupos registrados)\n"; return; }

    cout << "  " << left
         << setw(4)  << "ID"
         << setw(35) << "Nombre"
         << setw(10) << "Categoría"
         << setw(6)  << "Año"
         << "Estado\n";
    cout << "  " << string(70, '-') << "\n";

    Grupo* actual = lista.cabeza;
    while (actual) {
        cout << "  "
             << setw(4)  << actual->id
             << setw(35) << actual->nombre
             << setw(10) << actual->categoria
             << setw(6)  << actual->anioFundacion
             << (actual->activo ? "Activo" : "Inactivo") << "\n";
        actual = actual->siguiente;
    }
}

Grupo* buscarGrupo(ListaGrupos& lista, int id) {
    Grupo* actual = lista.cabeza;
    while (actual) {
        if (actual->id == id) return actual;
        actual = actual->siguiente;
    }
    return nullptr;
}

void eliminarGrupo(ListaGrupos& lista, int id) {
    Grupo* actual = lista.cabeza;
    Grupo* anterior = nullptr;
    while (actual) {
        if (actual->id == id) {
            if (anterior) anterior->siguiente = actual->siguiente;
            else lista.cabeza = actual->siguiente;
            lista.total--;
            delete actual;
            cout << "  ✔ Grupo eliminado.\n";
            return;
        }
        anterior = actual;
        actual   = actual->siguiente;
    }
    cout << "  ✘ Grupo no encontrado.\n";
}

void desactivarGrupo(ListaGrupos& lista, int id) {
    Grupo* g = buscarGrupo(lista, id);
    if (g) { g->activo = false; cout << "  ✔ Grupo desactivado.\n"; }
    else   cout << "  ✘ Grupo no encontrado.\n";
}

void modificarGrupo(ListaGrupos& lista, int id) {
    Grupo* g = buscarGrupo(lista, id);
    if (!g) { cout << "  ✘ Grupo no encontrado.\n"; return; }

    // encabezado("MODIFICAR GRUPO");
    string tmp;
    tmp = leerLinea("Nombre [" + g->nombre + "]: ");
    if (!tmp.empty()) g->nombre = tmp;
    tmp = leerLinea("Líder [" + g->lider + "]: ");
    if (!tmp.empty()) g->lider = tmp;
    tmp = leerLinea("Categoría [" + g->categoria + "]: ");
    if (!tmp.empty()) g->categoria = tmp;
    cout << "  ✔ Grupo actualizado.\n";
}



void guardarDatos(ListaGrupos& lista) {
    // -- Guardar grupos --
    ofstream fg("grupos.csv");
    fg << "id,nombre,lider,urlGruplac,categoria,anioFundacion,activo\n";
    Grupo* g = lista.cabeza;
    while (g) {
        fg << g->id << "," << g->nombre << "," << g->lider << ","
           << g->urlGruplac << "," << g->categoria << ","
           << g->anioFundacion << "," << g->activo << "\n";

        // -- Guardar investigadores del grupo --
        ofstream fi("investigadores_" + to_string(g->id) + ".csv");
        fi << "id,nombre,correo,urlCvlac,categoria,activo\n";
        Investigador* inv = g->investigadores;
        while (inv) {
            fi << inv->id << "," << inv->nombre << "," << inv->correo << ","
               << inv->urlCvlac << "," << inv->categoria << "," << inv->activo << "\n";

            // -- Guardar productos del investigador --
            ofstream fp("productos_inv_" + to_string(inv->id) + ".csv");
            fp << "id,tipo,categoria,titulo,revista,autores,anio,doi_isbn,activo,peso\n";
            Producto* pr = inv->productos;
            while (pr) {
                fp << pr->id << "," << pr->tipo << "," << pr->categoria << ","
                   << pr->titulo << "," << pr->revista << "," << pr->autores << ","
                   << pr->anio << "," << pr->doi_isbn << ","
                   << pr->activo << "," << pr->pesoRelativo << "\n";
                pr = pr->siguiente;
            }
            inv = inv->siguiente;
        }

        // -- Guardar productos del grupo --
        ofstream fp2("productos_grp_" + to_string(g->id) + ".csv");
        fp2 << "id,tipo,categoria,titulo,revista,autores,anio,doi_isbn,activo,peso\n";
        Producto* pr2 = g->productos;
        while (pr2) {
            fp2 << pr2->id << "," << pr2->tipo << "," << pr2->categoria << ","
                << pr2->titulo << "," << pr2->revista << "," << pr2->autores << ","
                << pr2->anio << "," << pr2->doi_isbn << ","
                << pr2->activo << "," << pr2->pesoRelativo << "\n";
            pr2 = pr2->siguiente;
        }
        g = g->siguiente;
    }
    cout << "  ✔ Datos guardados en archivos CSV.\n";
}

void cargarProductosDesdeCSV(Producto*& lista, const string& archivo) {
    ifstream f(archivo);
    if (!f.is_open()) return;
    string linea;
    getline(f, linea); // cabecera
    while (getline(f, linea)) {
        stringstream ss(linea);
        Producto* p = new Producto();
        string campo;
        getline(ss, campo, ','); p->id        = stoi(campo);
        getline(ss, p->tipo,      ',');
        getline(ss, p->categoria, ',');
        getline(ss, p->titulo,    ',');
        getline(ss, p->revista,   ',');
        getline(ss, p->autores,   ',');
        getline(ss, campo, ',');    p->anio    = stoi(campo);
        getline(ss, p->doi_isbn,  ',');
        getline(ss, campo, ',');    p->activo  = (campo == "1");
        getline(ss, campo, ',');    p->pesoRelativo = stod(campo);
        p->siguiente = nullptr;
        insertarProducto(lista, p);
        if (p->id >= contadorProductos) contadorProductos = p->id + 1;
    }
}

void cargarDatos(ListaGrupos& lista) {
    ifstream fg("grupos.csv");
    if (!fg.is_open()) { cout << "  No se encontró archivo grupos.csv\n"; return; }

    string linea;
    getline(fg, linea); // cabecera
    while (getline(fg, linea)) {
        stringstream ss(linea);
        Grupo* g = new Grupo();
        string campo;
        getline(ss, campo, ',');      g->id            = stoi(campo);
        getline(ss, g->nombre,   ',');
        getline(ss, g->lider,    ',');
        getline(ss, g->urlGruplac, ',');
        getline(ss, g->categoria, ',');
        getline(ss, campo, ',');      g->anioFundacion = stoi(campo);
        getline(ss, campo, ',');      g->activo        = (campo == "1");
        g->investigadores = nullptr;
        g->productos      = nullptr;
        g->siguiente      = nullptr;
        if (g->id >= contadorGrupos) contadorGrupos = g->id + 1;

        // Cargar productos del grupo
        cargarProductosDesdeCSV(g->productos,
            "productos_grp_" + to_string(g->id) + ".csv");

        insertarGrupo(lista, g);
    }
    cout << "  ✔ Datos cargados desde CSV.\n";
}



void resumenEstadistico(ListaGrupos& lista) {
   // encabezado("RESUMEN ESTADÍSTICO DEL SISTEMA");

    int totalGrupos = 0, totalInv = 0, totalProd = 0;
    double maxIPC = 0; string mejorGrupo = "";

    Grupo* g = lista.cabeza;
    while (g) {
        if (!g->activo) { g = g->siguiente; continue; }
        totalGrupos++;

        int invCount = 0;
        Investigador* inv = g->investigadores;
        while (inv) { if (inv->activo) invCount++; inv = inv->siguiente; }
        totalInv += invCount;

        int prodCount = 0;
        Producto* p = g->productos;
        while (p) { if (p->activo) prodCount++; p = p->siguiente; }
        totalProd += prodCount;

        double ipc = calcularIndicador(g->productos);
        if (ipc > maxIPC) { maxIPC = ipc; mejorGrupo = g->nombre; }

        cout << "  Grupo: " << left << setw(30) << g->nombre
             << " | Investigadores: " << setw(3) << invCount
             << " | Productos: " << setw(3) << prodCount
             << " | IPC: " << fixed << setprecision(2) << ipc << "\n";

        g = g->siguiente;
    }

    cout << "\n  " << string(60, '─') << "\n";
    cout << "  Total grupos activos      : " << totalGrupos << "\n";
    cout << "  Total investigadores      : " << totalInv    << "\n";
    cout << "  Total productos           : " << totalProd   << "\n";
    if (!mejorGrupo.empty())
        cout << "  Grupo con mayor IPC       : " << mejorGrupo
             << " (" << fixed << setprecision(4) << maxIPC << ")\n";
}


#if CURL_AVAILABLE
static size_t writeCallback(void* contenido, size_t tam, size_t n, string* salida) {
    salida->append((char*)contenido, tam * n);
    return tam * n;
}

string descargarURL(const string& url) {
    CURL* curl = curl_easy_init();
    string resultado;
    if (curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, writeCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &resultado);
        curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);
        curl_easy_setopt(curl, CURLOPT_SSL_VERIFYPEER, 0L);
        CURLcode res = curl_easy_perform(curl);
        if (res != CURLE_OK)
            cout << "  Error curl: " << curl_easy_strerror(res) << "\n";
        curl_easy_cleanup(curl);
    }
    return resultado;
}
#else
string descargarURL(const string& url) {
    cout << "  [!] libcurl no disponible. Compilar con -lcurl\n";
    cout << "      URL solicitada: " << url << "\n";
    return "";
}
#endif

void cargarDesdeURL(ListaGrupos& lista) {
    // encabezado("CARGAR DATOS DESDE URL");
    cout << "  Ejemplo GrupLAC: https://scienti.minciencias.gov.co/gruplac/...\n";
    cout << "  Ejemplo CvLAC  : https://scienti.minciencias.gov.co/cvlac/...\n\n";
    string url = leerLinea("Ingrese la URL: ");

    string html = descargarURL(url);
    if (html.empty()) { cout << "  ✘ No se pudo obtener contenido.\n"; return; }

    // Guardar HTML crudo para procesamiento posterior
    ofstream out("descarga.html");
    out << html;
    cout << "  ✔ Contenido descargado y guardado en descarga.html (" << html.size() << " bytes)\n";
    cout << "  (El parsing completo de SCIENTI requiere un parser HTML adicional)\n";
}



void menuProductos(Producto*& lista, const string& contexto) {
    int op;
    do {
        // encabezado("PRODUCTOS - " + contexto);
        cout << "  1. Agregar producto\n";
        cout << "  2. Listar productos\n";
        cout << "  3. Buscar producto\n";
        cout << "  4. Modificar producto\n";
        cout << "  5. Desactivar producto\n";
        cout << "  6. Eliminar producto\n";
        cout << "  7. Calcular IPC\n";
        cout << "  0. Volver\n";
        op = leerEntero("Opción: ");

        switch (op) {
            case 1: insertarProducto(lista, crearProducto()); pausar(); break;
            case 2: {
                int anio = leerEntero("Filtrar desde año (0=todos): ");
                listarProductos(lista, anio); pausar(); break;
            }
            case 3: {
                int id = leerEntero("ID del producto: ");
                Producto* p = buscarProducto(lista, id);
                if (p) {
                    cout << "\n  ID      : " << p->id
                         << "\n  Título  : " << p->titulo
                         << "\n  Autores : " << p->autores
                         << "\n  Año     : " << p->anio
                         << "\n  Cat     : " << p->categoria
                         << "\n  Peso    : " << p->pesoRelativo << "\n";
                } else cout << "  ✘ No encontrado.\n";
                pausar(); break;
            }
            case 4: { int id = leerEntero("ID a modificar: "); modificarProducto(lista, id); pausar(); break; }
            case 5: { int id = leerEntero("ID a desactivar: "); desactivarProducto(lista, id); pausar(); break; }
            case 6: { int id = leerEntero("ID a eliminar: ");  eliminarProducto(lista, id);   pausar(); break; }
            case 7: mostrarIndicador(contexto, lista); pausar(); break;
        }
    } while (op != 0);
}

void menuInvestigadores(Investigador*& lista) {
    int op;
    do {
        // encabezado("INVESTIGADORES");
        cout << "  1. Agregar investigador\n";
        cout << "  2. Listar investigadores\n";
        cout << "  3. Buscar investigador\n";
        cout << "  4. Modificar investigador\n";
        cout << "  5. Desactivar investigador\n";
        cout << "  6. Eliminar investigador\n";
        cout << "  7. Gestionar productos de un investigador\n";
        cout << "  0. Volver\n";
        op = leerEntero("Opción: ");

        switch (op) {
            case 1: insertarInvestigador(lista, crearInvestigador()); pausar(); break;
            case 2: listarInvestigadores(lista); pausar(); break;
            case 3: {
                int id = leerEntero("ID del investigador: ");
                Investigador* inv = buscarInvestigador(lista, id);
                if (inv)
                    cout << "\n  ID: " << inv->id << " | " << inv->nombre
                         << " | " << inv->categoria << " | " << inv->correo << "\n";
                else cout << "  ✘ No encontrado.\n";
                pausar(); break;
            }
            case 4: { int id = leerEntero("ID a modificar: ");  modificarInvestigador(lista, id);  pausar(); break; }
            case 5: { int id = leerEntero("ID a desactivar: "); desactivarInvestigador(lista, id); pausar(); break; }
            case 6: { int id = leerEntero("ID a eliminar: ");   eliminarInvestigador(lista, id);   pausar(); break; }
            case 7: {
                int id = leerEntero("ID del investigador: ");
                Investigador* inv = buscarInvestigador(lista, id);
                if (inv) menuProductos(inv->productos, "Inv: " + inv->nombre);
                else cout << "  ✘ No encontrado.\n";
                break;
            }
        }
    } while (op != 0);
}

void menuGrupos(ListaGrupos& lista) {
    int op;
    do {
        // encabezado("GRUPOS DE INVESTIGACIÓN");
        cout << "  1. Agregar grupo\n";
        cout << "  2. Listar grupos\n";
        cout << "  3. Buscar grupo\n";
        cout << "  4. Modificar grupo\n";
        cout << "  5. Desactivar grupo\n";
        cout << "  6. Eliminar grupo\n";
        cout << "  7. Gestionar investigadores del grupo\n";
        cout << "  8. Gestionar productos del grupo\n";
        cout << "  9. Calcular IPC del grupo\n";
        cout << "  0. Volver\n";
        op = leerEntero("Opción: ");

        switch (op) {
            case 1: insertarGrupo(lista, crearGrupo()); pausar(); break;
            case 2: listarGrupos(lista); pausar(); break;
            case 3: {
                int id = leerEntero("ID del grupo: ");
                Grupo* g = buscarGrupo(lista, id);
                if (g)
                    cout << "\n  ID: " << g->id << " | " << g->nombre
                         << " | Cat: " << g->categoria
                         << " | Líder: " << g->lider << "\n";
                else cout << "  ✘ No encontrado.\n";
                pausar(); break;
            }
            case 4: { int id = leerEntero("ID a modificar: ");  modificarGrupo(lista, id);  pausar(); break; }
            case 5: { int id = leerEntero("ID a desactivar: "); desactivarGrupo(lista, id); pausar(); break; }
            case 6: { int id = leerEntero("ID a eliminar: ");   eliminarGrupo(lista, id);   pausar(); break; }
            case 7: {
                int id = leerEntero("ID del grupo: ");
                Grupo* g = buscarGrupo(lista, id);
                if (g) menuInvestigadores(g->investigadores);
                else cout << "  ✘ No encontrado.\n";
                break;
            }
            case 8: {
                int id = leerEntero("ID del grupo: ");
                Grupo* g = buscarGrupo(lista, id);
                if (g) menuProductos(g->productos, "Grupo: " + g->nombre);
                else cout << "  ✘ No encontrado.\n";
                break;
            }
            case 9: {
                int id = leerEntero("ID del grupo: ");
                Grupo* g = buscarGrupo(lista, id);
                if (g) mostrarIndicador(g->nombre, g->productos);
                else cout << "  ✘ No encontrado.\n";
                pausar(); break;
            }
        }
    } while (op != 0);
}


int main() {
    ListaGrupos sistema;
    sistema.cabeza = nullptr;
    sistema.total  = 0;

//    encabezado("PEA - PROGRAMA ESTADÍSTICO DE ANÁLISIS");
    cout << "  Universidad Popular del Cesar\n";
    cout << "  Estructura de Datos - Parcial 2 - 2026\n\n";

    cout << "  ¿Desea cargar datos guardados previamente? (s/n): ";
    char resp;
    cin >> resp; limpiarBuffer();
    if (resp == 's' || resp == 'S') cargarDatos(sistema);

    int op;
    do {
        // encabezado("MENÚ PRINCIPAL");
        cout << "\n  1. Gestionar Grupos de Investigación\n";
        cout << "  2. Resumen Estadístico\n";
        cout << "  3. Cargar datos desde URL (SCIENTI)\n";
        cout << "  4. Guardar datos\n";
        cout << "  0. Salir\n";
        op = leerEntero("Opción: ");

        switch (op) {
            case 1: menuGrupos(sistema); break;
            case 2: resumenEstadistico(sistema); pausar(); break;
            case 3: cargarDesdeURL(sistema); pausar(); break;
            case 4: guardarDatos(sistema); pausar(); break;
            case 0:
                cout << "\n  ¿Guardar antes de salir? (s/n): ";
                cin >> resp; limpiarBuffer();
                if (resp == 's' || resp == 'S') guardarDatos(sistema);
                cout << "\n  ¡Hasta luego!\n\n";
                break;
        }
    } while (op != 0);

    return 0;
}
