#ifndef VENTANAHISTORIAL_H
#define VENTANAHISTORIAL_H

#include "wxfb_project.h" // Incluye el diseño base
#include "Gestor.h"       // Para leer los datos

// Heredamos de FrameHistorial (el nombre que pusimos en wxFormBuilder)
class VentanaHistorial : public FrameHistorial {
protected:
	void OnDobleClickHistorialCompra( wxListEvent& event )  override;

public:
	VentanaHistorial(wxWindow* parent);
	void OnDobleClickHistorialVenta(wxListEvent& event);
	
private:
	Gestor gestor; // Instancia local para leer los archivos
	
	void CargarVentas();
	void CargarCompras();
};

#endif
