#ifndef INTERFAZ_H
#define INTERFAZ_H
#include "wxfb_project.h"
#include "Gestor.h" 
#include <vector>

// Estructura para el carrito


class Interfaz : public wxfbExample {
protected:
	void OnBusquedaCompra( wxCommandEvent& event )  override;
	// Eventos que sobreescribimos de la clase base
	void OnDobleClickProducto( wxListEvent& event ) override;
	void OnBotonCobrar( wxCommandEvent& event ) override;
	void OnBotonConfirmarCompra( wxCommandEvent& event ) override;
	void OnDobleClickReponer( wxListEvent& event ) override;
	void OnBotonHistorial(wxCommandEvent& event) override;
	void OnBotonNuevo(wxCommandEvent& event) override;
	void OnDobleClickCarrito( wxListEvent& event ) override;
	void OnBotonLimpiar( wxCommandEvent& event ) override;
	void OnDobleClickCarritoCompras( wxListEvent& event ) override;
	void OnBotonLimpiarCarritoCompras( wxCommandEvent& event ) override;
	// Si creaste el botón "Nuevo", descomenta esto:
	// void OnBotonNuevo( wxCommandEvent& event ) override;
	
public:
	Interfaz(wxWindow* parent);
	~Interfaz();
	
private:
	Gestor gestor; // Tu cerebro lógico
	
	// DATOS EN MEMORIA (Vectores y Totales)
	std::vector<ItemVenta> carrito;         // Carrito de Ventas
	std::vector<ItemVenta> carritoCompras;  // Carrito de Reposición
	
	float totalGeneral; // Total de Venta ($)
	float totalCompra;  // Total de Compra ($)
	
	// FUNCIONES AUXILIARES VISUALES
	void ConfigurarColumnas(); 
	void RefrescarLista(); 
	void OnBusquedaProducto(wxCommandEvent& event) override;
	void ActualizarCarritoVisual();
	void ActualizarCarritoComprasVisual();
};

#endif
