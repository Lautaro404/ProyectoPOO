#include "VentanaHistorial.h"
#include <vector>
#include <wx/string.h>
#include "wxfb_project.h"

using namespace std;

VentanaHistorial::VentanaHistorial(wxWindow* parent) : FrameHistorial(parent) {
	// --- Pestaña VENTAS ---
	ListaLogVentas->InsertColumn(0, "Fecha", wxLIST_FORMAT_LEFT, 120); // Columna 0
	ListaLogVentas->InsertColumn(1, "ID Op.", wxLIST_FORMAT_LEFT, 100); // Columna 1
	ListaLogVentas->InsertColumn(2, "Total", wxLIST_FORMAT_LEFT, 90);
	
	// --- Pestaña COMPRAS ---
	ListaLogCompras->InsertColumn(0, "Fecha", wxLIST_FORMAT_LEFT, 120);
	ListaLogCompras->InsertColumn(1, "ID Op.", wxLIST_FORMAT_LEFT, 100);
	ListaLogCompras->InsertColumn(2, "Costo", wxLIST_FORMAT_LEFT, 90);
	
	CargarVentas();
	CargarCompras();
}

void VentanaHistorial::CargarVentas() {
	// CAMBIO AQUÍ: Usamos RegistroCabecera, no RegistroMovimiento
	vector<RegistroCabecera> lista = gestor.LeerCabeceraVentas();
	
	ListaLogVentas->DeleteAllItems();
	for(size_t i = 0; i < lista.size(); i++) {
		// Columna 0: Fecha
		long idx = ListaLogVentas->InsertItem(i, lista[i].fecha); 
		
		// Columna 1: ID (Cabecera tiene 'idTransaccion')
		ListaLogVentas->SetItem(idx, 1, wxString::Format("%04d", lista[i].idTransaccion));
		
		// Columna 2: Total (Cabecera tiene 'importeTotal')
		ListaLogVentas->SetItem(idx, 2, wxString::Format("$ %.2f", lista[i].importeTotal));
	}
}


void VentanaHistorial::CargarCompras() {
	// CAMBIO AQUÍ TAMBIÉN
	vector<RegistroCabecera> lista = gestor.LeerCabeceraCompras();
	
	ListaLogCompras->DeleteAllItems();
	for(size_t i = 0; i < lista.size(); i++) {
		long idx = ListaLogCompras->InsertItem(i, lista[i].fecha); 
		ListaLogCompras->SetItem(idx, 1, wxString::Format("%04d", lista[i].idTransaccion));
		ListaLogCompras->SetItem(idx, 2, wxString::Format("$ %.2f", lista[i].importeTotal));
	}
}

void VentanaHistorial::OnDobleClickHistorialVenta(wxListEvent& event) {
	// A. Obtener el ID de la transacción seleccionada
	long index = event.GetIndex();
	// Truco: Leemos el texto de la columna 1 (donde pusiste el ID)
	wxString strID = ListaLogVentas->GetItemText(index, 1); 
	long idOperacion;
	strID.ToLong(&idOperacion);
	
	// B. Crear la ventana de detalle
	DialogoDetalle* ventana = new DialogoDetalle(this);
	
	// Configurar columnas de la ventanita
	ventana->ListaDetalle->InsertColumn(0, "Producto", wxLIST_FORMAT_LEFT, 150);
	ventana->ListaDetalle->InsertColumn(1, "Cantidad", wxLIST_FORMAT_LEFT, 80);
	ventana->ListaDetalle->InsertColumn(2, "Subtotal", wxLIST_FORMAT_LEFT, 100);
	
	// C. Pedir al gestor SOLO los detalles de ESE id
	vector<RegistroDetalle> detalles = gestor.LeerDetalleVentas((int)idOperacion);
	
	// D. Llenar la lista
	for(size_t i=0; i<detalles.size(); i++) {
		long idx = ventana->ListaDetalle->InsertItem(i, detalles[i].nombreProducto);
		ventana->ListaDetalle->SetItem(idx, 1, wxString::Format("%d", detalles[i].cantidad));
		ventana->ListaDetalle->SetItem(idx, 2, wxString::Format("$ %.2f", detalles[i].subtotal));
	}
	
	// E. Mostrar
	ventana->ShowModal();
	ventana->Destroy();
}

void VentanaHistorial::OnDobleClickHistorialCompra(wxListEvent& event) {
	// 1. Obtener el índice de la fila seleccionada
	long index = event.GetIndex();
	
	// 2. Leer el ID de la transacción (Lo guardamos en la Columna 1)
	wxString strID = ListaLogCompras->GetItemText(index, 1);
	long idOperacion;
	if(!strID.ToLong(&idOperacion)) return; // Seguridad por si falla la conversión
	
	// 3. Crear la ventana de detalle (Reutilizamos la misma clase DialogoDetalle)
	DialogoDetalle* ventana = new DialogoDetalle(this);
	ventana->SetTitle("Detalle de Compra #" + strID); // Le ponemos un título bonito
	
	// 4. Configurar las columnas de la lista dentro del popup
	ventana->ListaDetalle->DeleteAllColumns();
	ventana->ListaDetalle->InsertColumn(0, "Producto", wxLIST_FORMAT_LEFT, 150);
	ventana->ListaDetalle->InsertColumn(1, "Cantidad Repuesta", wxLIST_FORMAT_LEFT, 110);
	ventana->ListaDetalle->InsertColumn(2, "Costo Subtotal", wxLIST_FORMAT_LEFT, 100);
	
	// 5. Pedir al gestor SOLO los detalles de ESTA compra
	vector<RegistroDetalle> detalles = gestor.LeerDetalleCompras((int)idOperacion);
	
	// 6. Llenar la lista del popup
	ventana->ListaDetalle->DeleteAllItems();
	for(size_t i=0; i<detalles.size(); i++) {
		long idx = ventana->ListaDetalle->InsertItem(i, detalles[i].nombreProducto);
		
		ventana->ListaDetalle->SetItem(idx, 1, wxString::Format("%d", detalles[i].cantidad));
		ventana->ListaDetalle->SetItem(idx, 2, wxString::Format("$ %.2f", detalles[i].subtotal));
	}
	
	// 7. Mostrar la ventana
	ventana->ShowModal();
	ventana->Destroy();
}

