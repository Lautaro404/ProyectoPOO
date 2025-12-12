///////////////////////////////////////////////////////////////////////////
// C++ code generated with wxFormBuilder (version May 29 2018)
// http://www.wxformbuilder.org/
//
// PLEASE DO *NOT* EDIT THIS FILE!
///////////////////////////////////////////////////////////////////////////

#ifndef __WXFB_PROJECT_H__
#define __WXFB_PROJECT_H__

#include <wx/artprov.h>
#include <wx/xrc/xmlres.h>
#include <wx/listctrl.h>
#include <wx/gdicmn.h>
#include <wx/font.h>
#include <wx/colour.h>
#include <wx/settings.h>
#include <wx/string.h>
#include <wx/sizer.h>
#include <wx/panel.h>
#include <wx/bitmap.h>
#include <wx/image.h>
#include <wx/icon.h>
#include <wx/textctrl.h>
#include <wx/button.h>
#include <wx/notebook.h>
#include <wx/imaglist.h>
#include <wx/frame.h>
#include <wx/stattext.h>
#include <wx/dialog.h>

///////////////////////////////////////////////////////////////////////////


///////////////////////////////////////////////////////////////////////////////
/// Class wxfbExample
///////////////////////////////////////////////////////////////////////////////
class wxfbExample : public wxFrame 
{
	private:
	
	protected:
		wxNotebook* Pestanias;
		wxPanel* Inicio;
		wxListCtrl* ListaProductos;
		wxPanel* m_panel2;
		wxTextCtrl* txtBuscadorCompras;
		wxListCtrl* ListaCompras;
		wxListCtrl* CarritoCompras;
		wxButton* btnReponer;
		wxButton* btnLimpiarCarritoCompras;
		wxPanel* m_panel3;
		wxTextCtrl* txtBuscadorVentas;
		wxListCtrl* ListaStockVentas;
		wxListCtrl* CarritoVentas;
		wxButton* btnCobrar;
		wxButton* btnLimpiarCarrito;
		wxButton* m_button4;
		wxButton* btnNuevoProducto;
		
		// Virtual event handlers, overide them in your derived class
		virtual void OnBusquedaCompra( wxCommandEvent& event ) { event.Skip(); }
		virtual void OnDobleClickReponer( wxListEvent& event ) { event.Skip(); }
		virtual void OnDobleClickCarritoCompras( wxListEvent& event ) { event.Skip(); }
		virtual void OnBotonConfirmarCompra( wxCommandEvent& event ) { event.Skip(); }
		virtual void OnBotonLimpiarCarritoCompras( wxCommandEvent& event ) { event.Skip(); }
		virtual void OnBusquedaProducto( wxCommandEvent& event ) { event.Skip(); }
		virtual void OnDobleClickProducto( wxListEvent& event ) { event.Skip(); }
		virtual void OnDobleClickCarrito( wxListEvent& event ) { event.Skip(); }
		virtual void OnBotonCobrar( wxCommandEvent& event ) { event.Skip(); }
		virtual void OnBotonLimpiar( wxCommandEvent& event ) { event.Skip(); }
		virtual void OnBotonHistorial( wxCommandEvent& event ) { event.Skip(); }
		virtual void OnBotonNuevo( wxCommandEvent& event ) { event.Skip(); }
		
	
	public:
		
		wxfbExample( wxWindow* parent, wxWindowID id = wxID_ANY, const wxString& title = wxEmptyString, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxSize( 1241,593 ), long style = wxDEFAULT_FRAME_STYLE|wxTAB_TRAVERSAL );
		
		~wxfbExample();
	
};

///////////////////////////////////////////////////////////////////////////////
/// Class DialogAlta
///////////////////////////////////////////////////////////////////////////////
class DialogAlta : public wxDialog 
{
	private:
	
	protected:
		wxStaticText* m_staticText6;
		wxStaticText* m_staticText1;
		wxStaticText* m_staticText2;
		wxStaticText* m_staticText3;
		wxStaticText* m_staticText4;
		wxStaticText* m_staticText5;
		wxButton* Aceptar;
		wxButton* Cancelar;
	
	public:
		wxTextCtrl* m_txtNombre;
		wxTextCtrl* m_txtProveedor;
		wxTextCtrl* m_txtLaboratorio;
		wxTextCtrl* m_txtPrecio;
		wxTextCtrl* m_txtStock;
		
		DialogAlta( wxWindow* parent, wxWindowID id = wxID_ANY, const wxString& title = wxT("Nuevo Producto"), const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxSize( 407,338 ), long style = wxDEFAULT_DIALOG_STYLE ); 
		~DialogAlta();
	
};

///////////////////////////////////////////////////////////////////////////////
/// Class FrameHistorial
///////////////////////////////////////////////////////////////////////////////
class FrameHistorial : public wxFrame 
{
	private:
	
	protected:
		wxNotebook* m_notebook5;
		wxPanel* m_panel4;
		wxListCtrl* ListaLogVentas;
		wxPanel* m_panel6;
		wxListCtrl* ListaLogCompras;
		
		// Virtual event handlers, overide them in your derived class
		virtual void OnDobleClickHistorialVenta( wxListEvent& event ) { event.Skip(); }
		virtual void OnDobleClickHistorialCompra( wxListEvent& event ) { event.Skip(); }
		
	
	public:
		
		FrameHistorial( wxWindow* parent, wxWindowID id = wxID_ANY, const wxString& title = wxT("Historial de Movimientos"), const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxSize( 1250,500 ), long style = wxDEFAULT_FRAME_STYLE|wxTAB_TRAVERSAL );
		
		~FrameHistorial();
	
};

///////////////////////////////////////////////////////////////////////////////
/// Class DialogoDetalle
///////////////////////////////////////////////////////////////////////////////
class DialogoDetalle : public wxDialog 
{
	private:
	
	protected:
		wxButton* Cancel;
	
	public:
		wxListCtrl* ListaDetalle;
		
		DialogoDetalle( wxWindow* parent, wxWindowID id = wxID_ANY, const wxString& title = wxT("Detalle de Operacion"), const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxSize( 363,280 ), long style = wxDEFAULT_DIALOG_STYLE ); 
		~DialogoDetalle();
	
};

#endif //__WXFB_PROJECT_H__
