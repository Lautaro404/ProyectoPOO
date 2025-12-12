#ifndef GESTOR_H
#define GESTOR_H

#include <vector>
#include <string>
#include "Productos.h" 
#include <ctime> // Necesario para la fecha
#include <wx/string.h>



struct ItemVenta {
	int idProducto;      
	wxString nombre;
	int cantidad;
	float subtotal;
	float precioUnitario;
};

struct RegistroCabecera {
	int idTransaccion;
	char fecha[20];
	float importeTotal;
	int cantidadItems; // Opcional: para saber cuántos productos distintos llevó
};


struct RegistroDetalle {
	int idTransaccion; // El link con la cabecera
	char nombreProducto[50];
	int cantidad;
	float subtotal;
	// float precioUnitario; // Opcional
};

// Estructura para guardar el historial de movimientos
struct RegistroMovimiento {
	char fecha[20];       // Ej: "10/12/2025 14:30"
	int IdTransaccion;
	char nombreProducto[50];
	int cantidad;
	float montoTotal;
};

struct ContadoresID {
	int ultimoIdVenta;
	int ultimoIdCompra;
};


class Gestor {
private:
	// El vector maestro de stock
	std::vector<Productos> ListaProductos; 
	
	// Método privado
	bool GuardarCambios(); 
	std::string ObtenerFechaActual();
	int idActualVentas;
	int idActualCompras;
	
	void CargarContadores();
	void GuardarContadores();
	
	// Función simplificada: solo devuelve el siguiente número
	int ObtenerSiguienteID(bool esVenta);
	
public:
	Gestor();
	~Gestor();
	
	// Carga inicial
	void LeerStock();
	const std::vector<Productos>& getListaProductos() const;
	
	// Operaciones de Negocio (Ahora guardan historial)
	bool ConfirmarCompra(std::vector<ItemVenta> carrito);
	bool ConfirmarVenta(std::vector<ItemVenta> carrito); 
	bool AgregarProductoNuevo(Productos nuevoProd); 
	
	
	std::vector<RegistroCabecera> LeerCabeceraVentas();
	std::vector<RegistroDetalle> LeerDetalleVentas(int idBuscado); // Filtra por ID
	
	std::vector<RegistroCabecera> LeerCabeceraCompras();
	std::vector<RegistroDetalle> LeerDetalleCompras(int idBuscado);
	
//	// Nuevos métodos para leer los reportes
//	std::vector<RegistroMovimiento> LeerHistorialVentas();
//	std::vector<RegistroMovimiento> LeerHistorialCompras();
};

#endif
