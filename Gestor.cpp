#include "Gestor.h"
#include <fstream>
#include <cstring>  // Para strncpy y strcmp
#include <iostream> 

using namespace std;

Gestor::Gestor() {
	idActualVentas = 0;
	idActualCompras = 0;
	CargarContadores();
}

Gestor::~Gestor() {
}



void Gestor::CargarContadores() {
	ifstream archi("Config.dat", ios::binary);
	if (archi.is_open()) {
		ContadoresID aux;
		archi.read(reinterpret_cast<char*>(&aux), sizeof(ContadoresID));
		idActualVentas = aux.ultimoIdVenta;
		idActualCompras = aux.ultimoIdCompra;
		archi.close();
	} else {
		idActualVentas = 0;
		idActualCompras = 0;
	}
}

void Gestor::GuardarContadores() {
	ContadoresID aux;
	aux.ultimoIdVenta = idActualVentas;
	aux.ultimoIdCompra = idActualCompras;
	
	ofstream archi("Config.dat", ios::binary | ios::trunc);
	if (archi.is_open()) {
		archi.write(reinterpret_cast<char*>(&aux), sizeof(ContadoresID));
		archi.close();
	}
}

// ------------------------------------------------------------
// NUEVO GENERADOR SIMPLE (Solo suma 1)
// ------------------------------------------------------------
int Gestor::ObtenerSiguienteID(bool esVenta) {
	if (esVenta) {
		idActualVentas++;
		GuardarContadores(); // Persistencia inmediata
		return idActualVentas;
	} else {
		idActualCompras++;
		GuardarContadores();
		return idActualCompras;
	}
}


// ------------------------------------------------------------
// LECTURA DE STOCK
// ------------------------------------------------------------
void Gestor::LeerStock() {
	ifstream archi("Stock.dat", ios::binary);
	ListaProductos.clear(); 
	
	if (archi.is_open()) {
		Productos temp;
		while (archi.read(reinterpret_cast<char*>(&temp), sizeof(Productos))) {
			ListaProductos.push_back(temp);
		}
		archi.close();
	}
}

const vector<Productos>& Gestor::getListaProductos() const {
	return ListaProductos;
}

// ------------------------------------------------------------
// GUARDADO DE STOCK (Privado)
// ------------------------------------------------------------
bool Gestor::GuardarCambios() {
	ofstream archi("Stock.dat", ios::binary | ios::trunc);
	if (!archi.is_open()) return false;
	
	Productos aux;
	for (size_t i = 0; i < ListaProductos.size(); i++) {
		aux = ListaProductos[i];
		archi.write(reinterpret_cast<char*>(&aux), sizeof(aux));
	}
	archi.close();
	return true;
}

// ------------------------------------------------------------
// VENTA (Resta Stock + Guarda en Historial)
// ------------------------------------------------------------
// VENTA (Actualizado con Fecha e ID)
// ------------------------------------------------------------
bool Gestor::ConfirmarVenta(vector<ItemVenta> carrito) {
	if (carrito.empty()) return false;
	
	// 1. Generar ID Único para toda la operación
	int idOperacion = ObtenerSiguienteID(true); // true = Venta
	string fecha = ObtenerFechaActual();
	float totalOperacion = 0;
	
	// 2. Procesar cada item del carrito (Stock y Detalle)
	for (size_t i = 0; i < carrito.size(); i++) {
		
		// A. Descontar Stock (Buscamos el producto en la RAM y actualizamos)
		// Nota: carrito[i].idProducto debe ser el índice real del vector ListaProductos
		int idx = carrito[i].idProducto;
		ListaProductos[idx].RestarStock(carrito[i].cantidad);
		
		// B. Guardar en VENTAS_DETALLE.dat
		RegistroDetalle det;
		det.idTransaccion = idOperacion; // ¡El Link!
		strncpy(det.nombreProducto, carrito[i].nombre.mb_str(), 50);
		det.cantidad = carrito[i].cantidad;
		det.subtotal = carrito[i].subtotal;
		
		ofstream archivoDet("Ventas_Detalle.dat", ios::binary | ios::app);
		if (archivoDet.is_open()) {
			archivoDet.write(reinterpret_cast<char*>(&det), sizeof(RegistroDetalle));
			archivoDet.close();
		}
		
		// C. Sumar al total general
		totalOperacion += det.subtotal;
	}
	
	// 3. Guardar cambios de Stock en disco (una sola vez al final)
	GuardarCambios();
	
	// 4. Guardar en VENTAS_CABECERA.dat
	RegistroCabecera cab;
	cab.idTransaccion = idOperacion;
	strncpy(cab.fecha, fecha.c_str(), 20);
	cab.importeTotal = totalOperacion;
	cab.cantidadItems = carrito.size();
	
	ofstream archivoCab("Ventas_Cabecera.dat", ios::binary | ios::app);
	if (archivoCab.is_open()) {
		archivoCab.write(reinterpret_cast<char*>(&cab), sizeof(RegistroCabecera));
		archivoCab.close();
		return true;
	}
	
	return false;
}

// ------------------------------------------------------------
// COMPRA (Suma Stock + Guarda en Historial)
// ------------------------------------------------------------
bool Gestor::ConfirmarCompra(vector<ItemVenta> carrito) {
	if (carrito.empty()) return false;
	
	// 1. Generar ID Único para esta compra
	// Pasamos 'false' porque es Compra (usará el contador de compras)
	int idOperacion = ObtenerSiguienteID(false); 
	string fecha = ObtenerFechaActual();
	float totalOperacion = 0;
	
	// 2. Procesar cada item del carrito
	for (size_t i = 0; i < carrito.size(); i++) {
		
		// A. Aumentar Stock (Reponer)
		// Usamos el índice real guardado en idProducto
		int idx = carrito[i].idProducto;
		ListaProductos[idx].ReponerStock(carrito[i].cantidad);
		
		// B. Guardar en COMPRAS_DETALLE.dat
		RegistroDetalle det;
		det.idTransaccion = idOperacion; // El Link con la cabecera
		strncpy(det.nombreProducto, carrito[i].nombre.mb_str(), 50);
		det.cantidad = carrito[i].cantidad;
		det.subtotal = carrito[i].subtotal; // Asumimos que esto es Costo * Cantidad
		
		ofstream archivoDet("Compras_Detalle.dat", ios::binary | ios::app);
		if (archivoDet.is_open()) {
			archivoDet.write(reinterpret_cast<char*>(&det), sizeof(RegistroDetalle));
			archivoDet.close();
		}
		
		// C. Sumar al total general de la factura de compra
		totalOperacion += det.subtotal;
	}
	
	// 3. Guardar cambios de Stock en disco
	GuardarCambios();
	
	// 4. Guardar en COMPRAS_CABECERA.dat (El Resumen)
	RegistroCabecera cab;
	cab.idTransaccion = idOperacion;
	strncpy(cab.fecha, fecha.c_str(), 20);
	cab.importeTotal = totalOperacion;
	cab.cantidadItems = carrito.size();
	
	ofstream archivoCab("Compras_Cabecera.dat", ios::binary | ios::app);
	if (archivoCab.is_open()) {
		archivoCab.write(reinterpret_cast<char*>(&cab), sizeof(RegistroCabecera));
		archivoCab.close();
		return true;
	}
	
	return false;
}




vector<RegistroCabecera> Gestor::LeerCabeceraVentas() {
	vector<RegistroCabecera> lista;
	ifstream archi("Ventas_Cabecera.dat", ios::binary);
	if (archi.is_open()) {
		RegistroCabecera temp;
		while (archi.read(reinterpret_cast<char*>(&temp), sizeof(RegistroCabecera))) {
			lista.push_back(temp);
		}
		archi.close();
	}
	return lista;
}

vector<RegistroCabecera> Gestor::LeerCabeceraCompras() {
	vector<RegistroCabecera> lista;
	ifstream archi("Compras_Cabecera.dat", ios::binary);
	
	if (archi.is_open()) {
		RegistroCabecera temp;
		while (archi.read(reinterpret_cast<char*>(&temp), sizeof(RegistroCabecera))) {
			lista.push_back(temp);
		}
		archi.close();
	}
	return lista;
}

vector<RegistroDetalle> Gestor::LeerDetalleVentas(int idBuscado) {
	vector<RegistroDetalle> lista;
	ifstream archi("Ventas_Detalle.dat", ios::binary);
	if (archi.is_open()) {
		RegistroDetalle temp;
		while (archi.read(reinterpret_cast<char*>(&temp), sizeof(RegistroDetalle))) {
			// EL FILTRO MÁGICO: Solo devolvemos los que coinciden con el ID
			if (temp.idTransaccion == idBuscado) {
				lista.push_back(temp);
			}
		}
		archi.close();
	}
	return lista;
}

vector<RegistroDetalle> Gestor::LeerDetalleCompras(int idBuscado) {
	vector<RegistroDetalle> lista;
	ifstream archi("Compras_Detalle.dat", ios::binary);
	
	if (archi.is_open()) {
		RegistroDetalle temp;
		while (archi.read(reinterpret_cast<char*>(&temp), sizeof(RegistroDetalle))) {
			// FILTRO: Solo devolvemos los items que pertenezcan a ESTA compra
			if (temp.idTransaccion == idBuscado) {
				lista.push_back(temp);
			}
		}
		archi.close();
	}
	return lista;
}


// ------------------------------------------------------------
// ALTA (Nuevo Producto)
// ------------------------------------------------------------
bool Gestor::AgregarProductoNuevo(Productos nuevoProd) {
	for (size_t i = 0; i < ListaProductos.size(); i++) {
		if (strcmp(ListaProductos[i].getNombre(), nuevoProd.getNombre()) == 0) {
			return false; 
		}
	}
	ListaProductos.push_back(nuevoProd);
	return GuardarCambios();
}

// ------------------------------------------------------------
// MÉTODOS DE LECTURA DE HISTORIAL
// ------------------------------------------------------------
//vector<RegistroMovimiento> Gestor::LeerDetalleVentas() {
//	vector<RegistroMovimiento> lista;
//	ifstream archi("HistorialVentas.dat", ios::binary);
//	if (archi.is_open()) {
//		RegistroMovimiento temp;
//		while (archi.read(reinterpret_cast<char*>(&temp), sizeof(RegistroMovimiento))) {
//			lista.push_back(temp);
//		}
//		archi.close();
//	}
//	return lista;
//}
//
//vector<RegistroMovimiento> Gestor::LeerHistorialCompras() {
//	vector<RegistroMovimiento> lista;
//	ifstream archi("HistorialCompras.dat", ios::binary);
//	if (archi.is_open()) {
//		RegistroMovimiento temp;
//		while (archi.read(reinterpret_cast<char*>(&temp), sizeof(RegistroMovimiento))) {
//			lista.push_back(temp);
//		}
//		archi.close();
//	}
//	return lista;
//}




// NUEVO: GENERADOR DE FECHA
// ------------------------------------------------------------
string Gestor::ObtenerFechaActual() {
	time_t now = time(0);
	tm *ltm = localtime(&now);
	
	char buffer[20];
	// Formato: DD/MM/AAAA HH:MM
	sprintf(buffer, "%02d/%02d/%04d %02d:%02d", 
			ltm->tm_mday, 
			1 + ltm->tm_mon, 
			1900 + ltm->tm_year,
			ltm->tm_hour, 
			ltm->tm_min);
	
	return string(buffer);
}

// NUEVO: GENERADOR DE ID (Producto - Cantidad - Proveedor)
// ------------------------------------------------------------
//string Gestor::GenerarID(int idProducto, int cantidad, const char* proveedor) {
//	// Truco: Convertimos el nombre del proveedor en un número sumando sus letras
//	// Ej: "Bayer" -> B+a+y+e+r = 500 (aprox)
//	int idProv = 0;
//	int len = strlen(proveedor);
//	for(int i=0; i<len; i++) {
//		idProv += (int)proveedor[i];
//	}
//	
//	// Formateamos: 000-000-000
//	// %03d significa "numero de 3 cifras rellenado con ceros"
//	char buffer[30];
//	sprintf(buffer, "%03d-%03d-%03d", idProducto + 1, cantidad, idProv % 1000);
//	
//	return string(buffer);
//}
