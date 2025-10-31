#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include "rwstring.hpp"
using namespace std;

struct Producto {
    string sku;
    string descripcion;
    float costoFijo;
};

const int lsku {10};
const int ldesc {20};

struct Reparacion {
    string cliente;
    int tipoDeProducto;
    string sku;
    float costoDirecto;
    float presupuestado;
};

const int kcliente {15};
const int ksku {10};

fstream& operator>>(fstream& fs, Producto& p) {

    p.sku = readstring(fs, lsku);
    if (fs.eof()) return fs;
    p.descripcion = readstring(fs, ldesc);
    fs.read(reinterpret_cast<char*>(&p.costoFijo), sizeof(p.costoFijo));
    return fs;
}

fstream& operator>>(fstream& fs, Reparacion& r) {

    r.cliente = readstring(fs, kcliente);
    if (fs.eof()) return fs;
    fs.read(reinterpret_cast<char*>(&r.tipoDeProducto), sizeof(r.tipoDeProducto));
    r.sku = readstring(fs, ksku);
    fs.read(reinterpret_cast<char*>(&r.costoDirecto), sizeof(r.costoDirecto));
    fs.read(reinterpret_cast<char*>(&r.presupuestado), sizeof(r.presupuestado));
    return fs;
}


int critReparacion(Reparacion a, Reparacion b) {
    if (a.cliente != b.cliente) {
        return a.cliente.compare(b.cliente);
    }
    
    if (a.tipoDeProducto != b.tipoDeProducto) {
        return a.tipoDeProducto - b.tipoDeProducto;
    }
    
    return a.sku.compare(b.sku);
}

template <typename T>
void ordIntercambio(vector<T>& v, int (*criterio)(T, T)) {
   
    size_t n = v.size();
    bool huboCambio = true;
    
    for (size_t i = 0; i < n - 1 && huboCambio; ++i) {
        huboCambio = false;
        for (size_t j = 0; j < n - 1 - i; ++j) {
            
            if (criterio(v[j], v[j + 1]) > 0) {
                swap(v[j], v[j + 1]);
                huboCambio = true;
            }
        }
    }
}

template <typename T>
int busquedaLinealOrdenada(const vector<T>& v, string claveCliente) {
    for (size_t i = 0; i < v.size(); ++i) {
        if (v[i].cliente == claveCliente) {
            return i;
        }
        if (v[i].cliente > claveCliente) {
            return -1;
        }
    }
    return -1;
}

int critProductoSKU(Producto p, string sku) {
    return p.sku.compare(sku);
}

template <typename T, typename K>
int busquedaBinaria(const vector<T>& v, K clave, int (*criterio)(T, K)) {
    int inicio = 0;
    int fin = v.size() - 1;

    while (inicio <= fin) {
        int medio = inicio + (fin - inicio) / 2;
        
        int c = criterio(v[medio], clave);

        if (c == 0) {
            return medio;
        }
        if (c < 0) {
            inicio = medio + 1; 
        } else {
            fin = medio - 1; 
        }
    }
    return -1;
}

int main() {
    
    vector<Producto> vProductos;
    Producto prod;
    fstream archProd("productos.bin", ios::in | ios::binary);
    
    if (!archProd) {
        cout << "ERROR: No se pudo abrir productos.bin" << endl;
        return 1;
    }
    
    while (archProd >> prod) {
        vProductos.push_back(prod);
    }
    archProd.close();

    vector<Reparacion> vReparaciones;
    Reparacion rep;
    fstream archRep("reparaciones.bin", ios::in | ios::binary);

    if (!archRep) {
        cout << "ERROR: No se pudo abrir reparaciones.bin" << endl;
        return 1;
    }
    
    while (archRep >> rep) {
        vReparaciones.push_back(rep);
    }
    archRep.close();

    ordIntercambio(vReparaciones, critReparacion);
 
    
    string nombreCliente;
    string tipos[] = {"Electrónico", "Mecánico", "Mecatrónico"};

    cout << endl << "------------------------------------------" << endl;
    cout << "Ingrese el cliente a consultar: ";
    
    while (getline(cin, nombreCliente)) {

        if (nombreCliente.empty())
            break;

        int idx = busquedaLinealOrdenada(vReparaciones, nombreCliente);

       if (idx == -1) {
            cout << "No se encontraron reparaciones para el cliente." << endl;
        } else {
            double gananciaTotalCliente = 0;
            cout << "------------------------------------------" << endl;
          
            cout << "Reparaciones para: " << vReparaciones[idx].cliente << endl << endl;

            while (idx < vReparaciones.size() && vReparaciones[idx].cliente == nombreCliente) {
                
                Reparacion& r = vReparaciones[idx];

                int idxProd = busquedaBinaria(vProductos, r.sku, critProductoSKU);
                
                string descProd = "SKU NO ENCONTRADO";
                float costoFijo = 0;

                if (idxProd != -1) {
                    descProd = vProductos[idxProd].descripcion;
                    costoFijo = vProductos[idxProd].costoFijo;
                }

                cout << "  SKU: " << r.sku << endl;
                cout << "  Producto: " << descProd << endl;
                cout << "  Tipo Producto: " << tipos[r.tipoDeProducto] << endl;
                cout << "  Costo Fijo: " << costoFijo << endl;
                cout << "  Costo Directo: " << r.costoDirecto << endl;
                cout << "  Presupuestado: " << r.presupuestado << endl;

                double gananciaRep = r.presupuestado - (costoFijo + r.costoDirecto);
                gananciaTotalCliente += gananciaRep;
                cout << "  Ganancia Rep.: " << gananciaRep << endl << endl;

                idx++;
            }

            cout << "------------------------------------------" << endl;
            cout << "GANANCIA TOTAL para " << vReparaciones[idx-1].cliente << ": " << gananciaTotalCliente << endl;
            cout << "------------------------------------------" << endl;
        }

        cout << "Ingrese el cliente a consultar: ";
    }

    return 0;
}