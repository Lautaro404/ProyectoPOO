///////////////////////////////////////////////////////////////////////////
// C++ code generated with wxFormBuilder (version May 29 2018)
// http://www.wxformbuilder.org/
//
// PLEASE DO *NOT* EDIT THIS FILE!
///////////////////////////////////////////////////////////////////////////

#include "wxfb_project.h"

///////////////////////////////////////////////////////////////////////////

wxfbExample::wxfbExample( wxWindow* parent, wxWindowID id, const wxString& title, const wxPoint& pos, const wxSize& size, long style ) : wxFrame( parent, id, title, pos, size, style )
{
	this->SetSizeHints( wxDefaultSize, wxDefaultSize );
	this->SetBackgroundColour( wxSystemSettings::GetColour( wxSYS_COLOUR_BTNFACE ) );
	
	wxBoxSizer* bSizer3;
	bSizer3 = new wxBoxSizer( wxVERTICAL );
	
	Pestanias = new wxNotebook( this, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxNB_TOP );
	wxSize PestaniasImageSize = wxSize( 10,10 );
	int PestaniasIndex = 0;
	wxImageList* PestaniasImages = new wxImageList( PestaniasImageSize.GetWidth(), PestaniasImageSize.GetHeight() );
	Pestanias->AssignImageList( PestaniasImages );
	wxBitmap PestaniasBitmap;
	wxImage PestaniasImage;
	Inicio = new wxPanel( Pestanias, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxTAB_TRAVERSAL );
	wxBoxSizer* bSizer5;
	bSizer5 = new wxBoxSizer( wxHORIZONTAL );
	
	bSizer5->SetMinSize( wxSize( 1200,-1 ) ); 
	ListaProductos = new wxListCtrl( Inicio, wxID_ANY, wxPoint( -1,-1 ), wxSize( -1,-1 ), wxLC_REPORT|wxLC_SINGLE_SEL|wxLC_VRULES );
	ListaProductos->SetFont( wxFont( 14, wxFONTFAMILY_SWISS, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_NORMAL, false, wxT("Arial") ) );
	
	bSizer5->Add( ListaProductos, 1, wxEXPAND, 5 );
	
	
	Inicio->SetSizer( bSizer5 );
	Inicio->Layout();
	bSizer5->Fit( Inicio );
	Pestanias->AddPage( Inicio, wxT("Lista de Prodcutos"), true );
	m_panel2 = new wxPanel( Pestanias, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxTAB_TRAVERSAL );
	wxBoxSizer* bSizer6;
	bSizer6 = new wxBoxSizer( wxHORIZONTAL );
	
	wxBoxSizer* bSizer21;
	bSizer21 = new wxBoxSizer( wxVERTICAL );
	
	txtBuscadorCompras = new wxTextCtrl( m_panel2, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
	bSizer21->Add( txtBuscadorCompras, 0, wxALL, 5 );
	
	ListaCompras = new wxListCtrl( m_panel2, wxID_ANY, wxDefaultPosition, wxSize( 600,420 ), wxLC_REPORT );
	bSizer21->Add( ListaCompras, 0, wxALL, 5 );
	
	
	bSizer6->Add( bSizer21, 1, wxEXPAND, 5 );
	
	wxBoxSizer* bSizer62;
	bSizer62 = new wxBoxSizer( wxVERTICAL );
	
	CarritoCompras = new wxListCtrl( m_panel2, wxID_ANY, wxDefaultPosition, wxSize( 600,380 ), wxLC_REPORT );
	bSizer62->Add( CarritoCompras, 0, wxALL, 5 );
	
	wxBoxSizer* bSizer18;
	bSizer18 = new wxBoxSizer( wxHORIZONTAL );
	
	btnReponer = new wxButton( m_panel2, wxID_ANY, wxT("Comprar"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizer18->Add( btnReponer, 0, wxALIGN_BOTTOM|wxALIGN_LEFT|wxALL, 5 );
	
	btnLimpiarCarritoCompras = new wxButton( m_panel2, wxID_ANY, wxT("Vaciar Carrito"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizer18->Add( btnLimpiarCarritoCompras, 0, wxALIGN_BOTTOM|wxALIGN_LEFT|wxALL, 5 );
	
	
	bSizer62->Add( bSizer18, 1, wxEXPAND, 5 );
	
	
	bSizer6->Add( bSizer62, 1, wxEXPAND, 5 );
	
	
	m_panel2->SetSizer( bSizer6 );
	m_panel2->Layout();
	bSizer6->Fit( m_panel2 );
	Pestanias->AddPage( m_panel2, wxT("Compras"), false );
	m_panel3 = new wxPanel( Pestanias, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxTAB_TRAVERSAL );
	wxBoxSizer* bSizer7;
	bSizer7 = new wxBoxSizer( wxHORIZONTAL );
	
	wxBoxSizer* bSizer20;
	bSizer20 = new wxBoxSizer( wxVERTICAL );
	
	txtBuscadorVentas = new wxTextCtrl( m_panel3, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
	bSizer20->Add( txtBuscadorVentas, 0, wxALL, 5 );
	
	ListaStockVentas = new wxListCtrl( m_panel3, wxID_ANY, wxDefaultPosition, wxSize( 600,425 ), wxLC_REPORT|wxLC_SINGLE_SEL|wxLC_VRULES );
	bSizer20->Add( ListaStockVentas, 0, wxALL, 5 );
	
	
	bSizer7->Add( bSizer20, 1, wxEXPAND, 5 );
	
	wxBoxSizer* bSizer61;
	bSizer61 = new wxBoxSizer( wxVERTICAL );
	
	CarritoVentas = new wxListCtrl( m_panel3, wxID_ANY, wxDefaultPosition, wxSize( 600,380 ), wxLC_REPORT );
	bSizer61->Add( CarritoVentas, 0, wxALL|wxFIXED_MINSIZE|wxEXPAND, 5 );
	
	wxBoxSizer* bSizer17;
	bSizer17 = new wxBoxSizer( wxHORIZONTAL );
	
	btnCobrar = new wxButton( m_panel3, wxID_ANY, wxT("Cobrar"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizer17->Add( btnCobrar, 0, wxALIGN_BOTTOM|wxALIGN_LEFT|wxALL, 5 );
	
	btnLimpiarCarrito = new wxButton( m_panel3, wxID_ANY, wxT("Vaciar Carrito"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizer17->Add( btnLimpiarCarrito, 0, wxALIGN_BOTTOM|wxALIGN_LEFT|wxALL, 5 );
	
	
	bSizer61->Add( bSizer17, 1, wxEXPAND, 5 );
	
	
	bSizer7->Add( bSizer61, 1, wxEXPAND, 5 );
	
	
	m_panel3->SetSizer( bSizer7 );
	m_panel3->Layout();
	bSizer7->Fit( m_panel3 );
	Pestanias->AddPage( m_panel3, wxT("Ventas"), false );
	
	bSizer3->Add( Pestanias, 0, wxALL, 5 );
	
	wxBoxSizer* bSizer19;
	bSizer19 = new wxBoxSizer( wxHORIZONTAL );
	
	m_button4 = new wxButton( this, wxID_ANY, wxT("Historiales"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizer19->Add( m_button4, 0, wxALIGN_BOTTOM|wxALIGN_LEFT|wxALL, 5 );
	
	btnNuevoProducto = new wxButton( this, wxID_ANY, wxT("Agregar Nuevo Producto"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizer19->Add( btnNuevoProducto, 0, wxALIGN_BOTTOM|wxALIGN_LEFT|wxALL, 5 );
	
	
	bSizer3->Add( bSizer19, 1, wxEXPAND, 5 );
	
	
	this->SetSizer( bSizer3 );
	this->Layout();
	
	this->Centre( wxBOTH );
	
	// Connect Events
	txtBuscadorCompras->Connect( wxEVT_COMMAND_TEXT_UPDATED, wxCommandEventHandler( wxfbExample::OnBusquedaCompra ), NULL, this );
	ListaCompras->Connect( wxEVT_COMMAND_LIST_ITEM_ACTIVATED, wxListEventHandler( wxfbExample::OnDobleClickReponer ), NULL, this );
	CarritoCompras->Connect( wxEVT_COMMAND_LIST_ITEM_ACTIVATED, wxListEventHandler( wxfbExample::OnDobleClickCarritoCompras ), NULL, this );
	btnReponer->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( wxfbExample::OnBotonConfirmarCompra ), NULL, this );
	btnLimpiarCarritoCompras->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( wxfbExample::OnBotonLimpiarCarritoCompras ), NULL, this );
	txtBuscadorVentas->Connect( wxEVT_COMMAND_TEXT_UPDATED, wxCommandEventHandler( wxfbExample::OnBusquedaProducto ), NULL, this );
	ListaStockVentas->Connect( wxEVT_COMMAND_LIST_ITEM_ACTIVATED, wxListEventHandler( wxfbExample::OnDobleClickProducto ), NULL, this );
	CarritoVentas->Connect( wxEVT_COMMAND_LIST_ITEM_ACTIVATED, wxListEventHandler( wxfbExample::OnDobleClickCarrito ), NULL, this );
	btnCobrar->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( wxfbExample::OnBotonCobrar ), NULL, this );
	btnLimpiarCarrito->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( wxfbExample::OnBotonLimpiar ), NULL, this );
	m_button4->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( wxfbExample::OnBotonHistorial ), NULL, this );
	btnNuevoProducto->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( wxfbExample::OnBotonNuevo ), NULL, this );
}

wxfbExample::~wxfbExample()
{
	// Disconnect Events
	txtBuscadorCompras->Disconnect( wxEVT_COMMAND_TEXT_UPDATED, wxCommandEventHandler( wxfbExample::OnBusquedaCompra ), NULL, this );
	ListaCompras->Disconnect( wxEVT_COMMAND_LIST_ITEM_ACTIVATED, wxListEventHandler( wxfbExample::OnDobleClickReponer ), NULL, this );
	CarritoCompras->Disconnect( wxEVT_COMMAND_LIST_ITEM_ACTIVATED, wxListEventHandler( wxfbExample::OnDobleClickCarritoCompras ), NULL, this );
	btnReponer->Disconnect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( wxfbExample::OnBotonConfirmarCompra ), NULL, this );
	btnLimpiarCarritoCompras->Disconnect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( wxfbExample::OnBotonLimpiarCarritoCompras ), NULL, this );
	txtBuscadorVentas->Disconnect( wxEVT_COMMAND_TEXT_UPDATED, wxCommandEventHandler( wxfbExample::OnBusquedaProducto ), NULL, this );
	ListaStockVentas->Disconnect( wxEVT_COMMAND_LIST_ITEM_ACTIVATED, wxListEventHandler( wxfbExample::OnDobleClickProducto ), NULL, this );
	CarritoVentas->Disconnect( wxEVT_COMMAND_LIST_ITEM_ACTIVATED, wxListEventHandler( wxfbExample::OnDobleClickCarrito ), NULL, this );
	btnCobrar->Disconnect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( wxfbExample::OnBotonCobrar ), NULL, this );
	btnLimpiarCarrito->Disconnect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( wxfbExample::OnBotonLimpiar ), NULL, this );
	m_button4->Disconnect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( wxfbExample::OnBotonHistorial ), NULL, this );
	btnNuevoProducto->Disconnect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( wxfbExample::OnBotonNuevo ), NULL, this );
	
}

DialogAlta::DialogAlta( wxWindow* parent, wxWindowID id, const wxString& title, const wxPoint& pos, const wxSize& size, long style ) : wxDialog( parent, id, title, pos, size, style )
{
	this->SetSizeHints( wxDefaultSize, wxDefaultSize );
	
	wxBoxSizer* bSizer12;
	bSizer12 = new wxBoxSizer( wxVERTICAL );
	
	m_staticText6 = new wxStaticText( this, wxID_ANY, wxT("Para agregar un producto \ncomplete los datos"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText6->Wrap( -1 );
	bSizer12->Add( m_staticText6, 0, wxALL, 5 );
	
	wxBoxSizer* bSizer14;
	bSizer14 = new wxBoxSizer( wxHORIZONTAL );
	
	wxBoxSizer* bSizer11;
	bSizer11 = new wxBoxSizer( wxVERTICAL );
	
	m_staticText1 = new wxStaticText( this, wxID_ANY, wxT("Nombre"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText1->Wrap( -1 );
	bSizer11->Add( m_staticText1, 0, wxALL, 5 );
	
	m_txtNombre = new wxTextCtrl( this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
	bSizer11->Add( m_txtNombre, 0, wxALL, 5 );
	
	m_staticText2 = new wxStaticText( this, wxID_ANY, wxT("Proveedor"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText2->Wrap( -1 );
	bSizer11->Add( m_staticText2, 0, wxALL, 5 );
	
	m_txtProveedor = new wxTextCtrl( this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
	bSizer11->Add( m_txtProveedor, 0, wxALL, 5 );
	
	m_staticText3 = new wxStaticText( this, wxID_ANY, wxT("Laboratorio"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText3->Wrap( -1 );
	bSizer11->Add( m_staticText3, 0, wxALL, 5 );
	
	m_txtLaboratorio = new wxTextCtrl( this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
	bSizer11->Add( m_txtLaboratorio, 0, wxALL, 5 );
	
	
	bSizer14->Add( bSizer11, 1, wxEXPAND, 5 );
	
	wxBoxSizer* bSizer13;
	bSizer13 = new wxBoxSizer( wxVERTICAL );
	
	m_staticText4 = new wxStaticText( this, wxID_ANY, wxT("Precio P/u"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText4->Wrap( -1 );
	bSizer13->Add( m_staticText4, 0, wxALL, 5 );
	
	m_txtPrecio = new wxTextCtrl( this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
	bSizer13->Add( m_txtPrecio, 0, wxALL, 5 );
	
	m_staticText5 = new wxStaticText( this, wxID_ANY, wxT("Stock"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText5->Wrap( -1 );
	bSizer13->Add( m_staticText5, 0, wxALL, 5 );
	
	m_txtStock = new wxTextCtrl( this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
	bSizer13->Add( m_txtStock, 0, wxALL, 5 );
	
	
	bSizer14->Add( bSizer13, 1, wxEXPAND, 5 );
	
	
	bSizer12->Add( bSizer14, 1, wxEXPAND, 5 );
	
	wxBoxSizer* bSizer16;
	bSizer16 = new wxBoxSizer( wxHORIZONTAL );
	
	Aceptar = new wxButton( this, wxID_OK, wxT("Aceptar"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizer16->Add( Aceptar, 0, wxALIGN_BOTTOM|wxALIGN_LEFT|wxALL, 5 );
	
	Cancelar = new wxButton( this, wxID_CANCEL, wxT("Cancelar"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizer16->Add( Cancelar, 0, wxALIGN_BOTTOM|wxALIGN_LEFT|wxALL, 5 );
	
	
	bSizer12->Add( bSizer16, 1, wxEXPAND, 5 );
	
	
	this->SetSizer( bSizer12 );
	this->Layout();
	
	this->Centre( wxBOTH );
}

DialogAlta::~DialogAlta()
{
}

FrameHistorial::FrameHistorial( wxWindow* parent, wxWindowID id, const wxString& title, const wxPoint& pos, const wxSize& size, long style ) : wxFrame( parent, id, title, pos, size, style )
{
	this->SetSizeHints( wxDefaultSize, wxDefaultSize );
	
	wxBoxSizer* bSizer9;
	bSizer9 = new wxBoxSizer( wxVERTICAL );
	
	m_notebook5 = new wxNotebook( this, wxID_ANY, wxDefaultPosition, wxDefaultSize, 0 );
	m_panel4 = new wxPanel( m_notebook5, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxTAB_TRAVERSAL );
	wxBoxSizer* bSizer10;
	bSizer10 = new wxBoxSizer( wxVERTICAL );
	
	ListaLogVentas = new wxListCtrl( m_panel4, wxID_ANY, wxDefaultPosition, wxSize( 1210,480 ), wxLC_REPORT );
	bSizer10->Add( ListaLogVentas, 0, wxALL, 5 );
	
	
	m_panel4->SetSizer( bSizer10 );
	m_panel4->Layout();
	bSizer10->Fit( m_panel4 );
	m_notebook5->AddPage( m_panel4, wxT("Historial de Ventas"), false );
	m_panel6 = new wxPanel( m_notebook5, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxTAB_TRAVERSAL );
	wxBoxSizer* bSizer11;
	bSizer11 = new wxBoxSizer( wxVERTICAL );
	
	ListaLogCompras = new wxListCtrl( m_panel6, wxID_ANY, wxDefaultPosition, wxSize( 1210,480 ), wxLC_REPORT );
	bSizer11->Add( ListaLogCompras, 0, wxALL, 5 );
	
	
	m_panel6->SetSizer( bSizer11 );
	m_panel6->Layout();
	bSizer11->Fit( m_panel6 );
	m_notebook5->AddPage( m_panel6, wxT("Historial Compras"), false );
	
	bSizer9->Add( m_notebook5, 1, wxEXPAND | wxALL, 5 );
	
	
	this->SetSizer( bSizer9 );
	this->Layout();
	
	this->Centre( wxBOTH );
	
	// Connect Events
	ListaLogVentas->Connect( wxEVT_COMMAND_LIST_ITEM_ACTIVATED, wxListEventHandler( FrameHistorial::OnDobleClickHistorialVenta ), NULL, this );
	ListaLogCompras->Connect( wxEVT_COMMAND_LIST_ITEM_ACTIVATED, wxListEventHandler( FrameHistorial::OnDobleClickHistorialCompra ), NULL, this );
}

FrameHistorial::~FrameHistorial()
{
	// Disconnect Events
	ListaLogVentas->Disconnect( wxEVT_COMMAND_LIST_ITEM_ACTIVATED, wxListEventHandler( FrameHistorial::OnDobleClickHistorialVenta ), NULL, this );
	ListaLogCompras->Disconnect( wxEVT_COMMAND_LIST_ITEM_ACTIVATED, wxListEventHandler( FrameHistorial::OnDobleClickHistorialCompra ), NULL, this );
	
}

DialogoDetalle::DialogoDetalle( wxWindow* parent, wxWindowID id, const wxString& title, const wxPoint& pos, const wxSize& size, long style ) : wxDialog( parent, id, title, pos, size, style )
{
	this->SetSizeHints( wxDefaultSize, wxDefaultSize );
	
	wxBoxSizer* bSizer20;
	bSizer20 = new wxBoxSizer( wxVERTICAL );
	
	wxBoxSizer* bSizer22;
	bSizer22 = new wxBoxSizer( wxVERTICAL );
	
	ListaDetalle = new wxListCtrl( this, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxLC_REPORT );
	bSizer22->Add( ListaDetalle, 0, wxALL|wxEXPAND, 5 );
	
	
	bSizer20->Add( bSizer22, 1, wxEXPAND, 5 );
	
	Cancel = new wxButton( this, wxID_CANCEL, wxT("Cancelar"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizer20->Add( Cancel, 0, wxALIGN_LEFT|wxALL, 5 );
	
	
	this->SetSizer( bSizer20 );
	this->Layout();
	
	this->Centre( wxBOTH );
}

DialogoDetalle::~DialogoDetalle()
{
}
