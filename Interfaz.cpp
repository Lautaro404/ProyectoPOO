#include "Interfaz.h"
#include "VentanaHistorial.h"
#include <wx/window.h>
#include <wx/msgdlg.h>
#include <wx/textdlg.h>
#include <vector>

using namespace std;

// -----------------------------------------------------------------------------
// CONSTRUCTOR
// -----------------------------------------------------------------------------
Interfaz::Interfaz(wxWindow* parent) : wxfbExample(parent) {
	// Inicializar variables en 0 para evitar basura
	totalGeneral = 0;
	totalCompra = 0;
	
	// 1. Configurar Títulos de las Tablas
	ConfigurarColumnas();
	
	// 2. Cargar Stock del archivo
	gestor.LeerStock();
	
	// 3. Mostrar datos en pantalla
	RefrescarLista();
}

// -----------------------------------------------------------------------------
// CONFIGURACIÓN DE COLUMNAS (Una sola función para todas las listas)
// -----------------------------------------------------------------------------
void Interfaz::ConfigurarColumnas() {
	// 1. Pestaña Catálogo (Solo lectura)
	ListaProductos->DeleteAllColumns(); 
	ListaProductos->InsertColumn(0, "Nombre", wxLIST_FORMAT_LEFT, 160);
	ListaProductos->InsertColumn(1, "Proveedor", wxLIST_FORMAT_LEFT, 160);
	ListaProductos->InsertColumn(2, "Laboratorio", wxLIST_FORMAT_LEFT, 160);
	ListaProductos->InsertColumn(3, "Miligramos", wxLIST_FORMAT_LEFT, 110);
	ListaProductos->InsertColumn(4, "Presentacion", wxLIST_FORMAT_LEFT, 150);
	ListaProductos->InsertColumn(5, "Stock", wxLIST_FORMAT_LEFT, 80);
	ListaProductos->InsertColumn(6, "Precio", wxLIST_FORMAT_LEFT, 100);
	
	// 2. Pestaña Ventas (Lista Izquierda - Stock Disponible)
	ListaStockVentas->DeleteAllColumns();
	ListaStockVentas->InsertColumn(0, "Nombre", wxLIST_FORMAT_LEFT, 150);
	ListaStockVentas->InsertColumn(1,"Proveedor",wxLIST_FORMAT_LEFT,140);
	ListaStockVentas->InsertColumn(2, "Stock Actual", wxLIST_FORMAT_LEFT, 90);
	ListaStockVentas->InsertColumn(3, "Costo", wxLIST_FORMAT_LEFT, 100);
	
	// 3. Pestaña Ventas (Lista Derecha - Carrito)
	// Nota: Uso 'CarritoVentas' porque vi en tu código que así se llama
	CarritoVentas->DeleteAllColumns();
	CarritoVentas->InsertColumn(0, "Productos", wxLIST_FORMAT_LEFT, 130);
	CarritoVentas->InsertColumn(1, "Cantidad", wxLIST_FORMAT_LEFT, 80);
	CarritoVentas->InsertColumn(2, "Subtotal", wxLIST_FORMAT_LEFT, 100);
	
	// 4. Pestaña Compras (Izquierda - ListaCompras)
	ListaCompras->DeleteAllColumns();
	ListaCompras->InsertColumn(0, "Nombre", wxLIST_FORMAT_LEFT, 150);
	ListaCompras->InsertColumn(1, "Proveedor", wxLIST_FORMAT_LEFT, 140);
	ListaCompras->InsertColumn(2, "Stock Actual", wxLIST_FORMAT_LEFT, 90);
	ListaCompras->InsertColumn(3, "Costo", wxLIST_FORMAT_LEFT, 100);
	
	// 5. Pestaña Compras (Derecha - CarritoCompras)
	CarritoCompras->DeleteAllColumns();
	CarritoCompras->InsertColumn(0, "Productos", wxLIST_FORMAT_LEFT, 130);
	CarritoCompras->InsertColumn(1, "Cantidad", wxLIST_FORMAT_LEFT, 80);
	CarritoCompras->InsertColumn(2, "Subtotal", wxLIST_FORMAT_LEFT, 100);
	
	// 6. BuscadorVentas
	txtBuscadorVentas->SetHint("Buscar producto...");
	txtBuscadorCompras->SetHint ("Buscar producto...");
}

// -----------------------------------------------------------------------------
// REFRESCO DE LISTAS (CARGA DE DATOS)
// -----------------------------------------------------------------------------
void Interfaz::RefrescarLista() {
	const vector<Productos>& lista = gestor.getListaProductos(); 
	
	// 1. Leemos lo que hay escrito en AMBOS buscadores
	wxString filtroVentas = txtBuscadorVentas->GetValue().Upper();        // Buscador Pestaña 3
	wxString filtroCompras = txtBuscadorCompras->GetValue().Upper(); // Buscador Pestaña 2
	
	// --- PARTE A: Llenar Pestaña Catalogo ---
	ListaProductos->DeleteAllItems();
	for(size_t i = 0; i < lista.size(); i++) { 
		long index = ListaProductos->InsertItem(i, lista[i].getNombre());
		ListaProductos->SetItem(index, 1, lista[i].getProveedor());
		ListaProductos->SetItem(index, 2, lista[i].getLaboratorio());
		ListaProductos->SetItem(index, 3, wxString::Format("%d mg", lista[i].getMiligramos()));
		ListaProductos->SetItem(index, 4, wxString::Format("%d un.", lista[i].getCantComprimidos()));
		ListaProductos->SetItem(index, 5, wxString::Format("%d", lista[i].getStock()));
		ListaProductos->SetItem(index, 6, wxString::Format("$ %.2f", lista[i].getPrecio()));
		
		if (i % 2 == 0) ListaProductos->SetItemBackgroundColour(index, wxColour(240, 240, 240)); 
	}
	
	// --- PARTE B: Compras (USAMOS filtroCompras) ---
	ListaCompras->DeleteAllItems();
	for(size_t i = 0; i < lista.size(); i++) {
		wxString nombreProd = wxString::FromUTF8(lista[i].getNombre());
		
		// FILTRO DE COMPRAS
		if (filtroCompras.IsEmpty() || nombreProd.Upper().Contains(filtroCompras)) {
			long idx = ListaCompras->InsertItem(i, lista[i].getNombre());
			ListaCompras->SetItem(idx, 1, lista[i].getProveedor());
			ListaCompras->SetItem(idx, 2, wxString::Format("%d", lista[i].getStock()));
			ListaCompras->SetItem(idx, 3, wxString::Format("$ %.2f", lista[i].getPrecio()));
			if (lista[i].getStock() < 10) ListaCompras->SetItemTextColour(idx, *wxBLUE);
		}
	}
	
	// --- PARTE C: Ventas (USAMOS filtroVentas) ---
	ListaStockVentas->DeleteAllItems();
	for(size_t i = 0; i < lista.size(); i++) {
		wxString nombreProd = wxString::FromUTF8(lista[i].getNombre());
		
		// FILTRO DE VENTAS
		if (filtroVentas.IsEmpty() || nombreProd.Upper().Contains(filtroVentas)) {
			long idx = ListaStockVentas->InsertItem(i, lista[i].getNombre());
			ListaStockVentas->SetItem(idx, 1, wxString::Format(lista[i].getProveedor()));
			ListaStockVentas->SetItem(idx, 2, wxString::Format("%d", lista[i].getStock()));
			ListaStockVentas->SetItem(idx, 3, wxString::Format("$ %.2f", lista[i].getPrecio()));
			if (lista[i].getStock() < 10) ListaStockVentas->SetItemTextColour(idx, *wxRED);
		}
	}
	
}

// -----------------------------------------------------------------------------
// ACTUALIZAR VISUALIZACIÓN DEL CARRITO VENTAS
// -----------------------------------------------------------------------------
void Interfaz::ActualizarCarritoVisual() {
	CarritoVentas->DeleteAllItems();
	
	for(size_t i = 0; i < carrito.size(); i++) {
		long idx = CarritoVentas->InsertItem(i, carrito[i].nombre);
		CarritoVentas->SetItem(idx, 1, wxString::Format("%d", carrito[i].cantidad));
		CarritoVentas->SetItem(idx, 2, wxString::Format("$ %.2f", carrito[i].subtotal));
	}
}

// -----------------------------------------------------------------------------
// ACTUALIZAR VISUALIZACIÓN DEL CARRITO COMPRAS
// -----------------------------------------------------------------------------
void Interfaz::ActualizarCarritoComprasVisual() {
	CarritoCompras->DeleteAllItems();
	
	for(size_t i = 0; i < carritoCompras.size(); i++) {
		long idx = CarritoCompras->InsertItem(i, carritoCompras[i].nombre);
		CarritoCompras->SetItem(idx, 1, wxString::Format("%d", carritoCompras[i].cantidad));
		CarritoCompras->SetItem(idx, 2, wxString::Format("$ %.2f", carritoCompras[i].subtotal));
	}
}

// -----------------------------------------------------------------------------
// EVENTO: DOBLE CLIC EN VENTAS (AGREGAR AL CARRITO DE VENTAS)
// -----------------------------------------------------------------------------
void Interfaz::OnDobleClickProducto(wxListEvent& event) {
	// 1. OBTENER EL NOMBRE VISUAL
	// En lugar de confiar en el índice numérico, leemos el texto de la primera columna
	long visualIndex = event.GetIndex();
	wxString nombreSeleccionado = ListaStockVentas->GetItemText(visualIndex);
	
	// 2. BUSCAR EL PRODUCTO REAL EN EL VECTOR
	const std::vector<Productos>& stock = gestor.getListaProductos();
	int indexReal = -1;
	
	for(size_t i = 0; i < stock.size(); i++) {
		// Comparamos el nombre de la lista visual con el del vector
		// Usamos FromUTF8 por si tienes acentos o ñ
		if (nombreSeleccionado == wxString::FromUTF8(stock[i].getNombre())) {
			indexReal = i;
			break; // ¡Lo encontramos!
		}
	}
	
	// Seguridad: Si por algún motivo raro no lo encuentra, salimos
	if (indexReal == -1) return;
	
	// --- DE AQUÍ EN ADELANTE USAMOS 'indexReal' EN VEZ DE 'visualIndex' ---
	
	// 3. Validar Stock
	if (stock[indexReal].getStock() <= 0) {
		wxMessageBox("No hay stock disponible.", "Sin Stock");
		return;
	}
	
	// 4. Pedir cantidad
	wxString nombreProd = stock[indexReal].getNombre();
	wxString strCant = wxGetTextFromUser("Cantidad a vender de " + nombreProd + ":", "Agregar al Carrito", "1");
	
	if (strCant.IsEmpty()) return;
	
	long cantidad;
	if (!strCant.ToLong(&cantidad) || cantidad <= 0) {
		wxMessageBox("Debe ingresar un número válido mayor a 0.");
		return;
	}
	
	// 5. Validar que no pida más de lo que hay
	if (cantidad > stock[indexReal].getStock()) {
		wxMessageBox(wxString::Format("Stock insuficiente. Solo hay %d disponibles.", stock[indexReal].getStock()), "Error");
		return;
	}
	
	// 6. Crear el item para el carrito
	ItemVenta item;
	item.idProducto = indexReal; // Guardamos el índice real para descontar después
	item.nombre = nombreProd;
	item.cantidad = (int)cantidad;
	item.precioUnitario = stock[indexReal].getPrecio(); 
	item.subtotal = item.cantidad * item.precioUnitario;
	
	// 7. Agregar al carrito y actualizar
	carrito.push_back(item);
	totalGeneral += item.subtotal; 
	
	ActualizarCarritoVisual(); 
	
	txtBuscadorVentas->Clear();
	
}
// -----------------------------------------------------------------------------
// EVENTO: DOBLE CLIC EN COMPRAS (AGREGAR AL CARRITO DE REPOSICIÓN)
// -----------------------------------------------------------------------------
void Interfaz::OnDobleClickReponer(wxListEvent& event) {
	// 1. OBTENER EL NOMBRE DE LA LISTA VISUAL (Por si usaste el buscador)
	long visualIndex = event.GetIndex();
	wxString nombreSeleccionado = ListaCompras->GetItemText(visualIndex); 
	
	// 2. BUSCAR ESE NOMBRE EN EL VECTOR REAL
	const std::vector<Productos>& lista = gestor.getListaProductos();
	int indexReal = -1;
	
	for(size_t i = 0; i < lista.size(); i++) {
		// Comparamos el nombre visual con el del vector
		if (nombreSeleccionado == wxString::FromUTF8(lista[i].getNombre())) {
			indexReal = i;
			break;
		}
	}
	
	// Si no lo encuentra, salimos
	if (indexReal == -1) return;
	
	// --- A PARTIR DE AQUI USAMOS indexReal ---
	wxString nombreProd = lista[indexReal].getNombre();
	int stockActual = lista[indexReal].getStock();
	
	// 3. PREGUNTAR CANTIDAD A COMPRAR
	wxString mensaje = wxString::Format("Reponer: %s\nStock Actual: %d\n\n¿Cantidad a pedir?", nombreProd, stockActual);
	wxString strCant = wxGetTextFromUser(mensaje, "Orden de Compra", "50");
	
	if (strCant.IsEmpty()) return; // Usuario canceló
	
	long cantidad;
	if (strCant.ToLong(&cantidad) && cantidad > 0) {
		
		// 4. CREAR ITEM PARA EL CARRITO DE COMPRAS
		ItemVenta item;
		item.idProducto = indexReal; 
		item.nombre = nombreProd;
		item.cantidad = (int)cantidad;
		item.precioUnitario = lista[indexReal].getPrecio(); // Usamos el precio como costo referencia
		item.subtotal = item.cantidad * item.precioUnitario;
		
		// 5. AGREGAR AL VECTOR (CARRITO COMPRAS)
		carritoCompras.push_back(item);
		
		// 6. SUMAR AL TOTAL ACUMULADO
		totalCompra += item.subtotal;
		
		// 7. ACTUALIZAR LA LISTA DERECHA (VISUAL)
		ActualizarCarritoComprasVisual(); 
		
		
		txtBuscadorCompras->Clear();
		RefrescarLista();
		
	} else {
		wxMessageBox("Ingrese una cantidad válida mayor a 0.");
	}
}

// -----------------------------------------------------------------------------
// EVENTO: BOTÓN COBRAR (PROCESAR VENTA - RESTA STOCK)
// -----------------------------------------------------------------------------
void Interfaz::OnBotonCobrar(wxCommandEvent& event) {
	if (carrito.empty()) return;
	
	if (wxMessageBox("¿Confirmar venta?", "Cobrar", wxYES_NO) == wxYES) {
		
		// Llamada simple y limpia
		if (gestor.ConfirmarVenta(carrito)) {
			wxMessageBox("¡Venta registrada con éxito!");
			carrito.clear();
			totalGeneral = 0;
			ActualizarCarritoVisual();
			RefrescarLista();
		} else {
			wxMessageBox("Error al guardar venta.");
		}
	}
}

// -----------------------------------------------------------------------------
// EVENTO: BOTÓN CONFIRMAR COMPRA (PROCESAR INGRESO - SUMA STOCK)
// -----------------------------------------------------------------------------
void Interfaz::OnBotonConfirmarCompra(wxCommandEvent& event) {
	if (carritoCompras.empty()) return;
	
	if (wxMessageBox("¿Confirmar ingreso de mercadería?", "Confirmar", wxYES_NO) == wxYES) {
		
		// Llamada al nuevo método
		if (gestor.ConfirmarCompra(carritoCompras)) {
			wxMessageBox("¡Stock actualizado y compra registrada!");
			carritoCompras.clear();
			totalCompra = 0;
			ActualizarCarritoComprasVisual();
			RefrescarLista();
		} else {
			wxMessageBox("Error al guardar la compra.");
		}
	}
}

void Interfaz::OnBotonHistorial(wxCommandEvent& event) {
	// Creamos la ventana nueva
	VentanaHistorial* ventana = new VentanaHistorial(this);
	
	// La mostramos. Usamos Show() para que puedas tener las dos ventanas abiertas a la vez
	ventana->Show();
}


void Interfaz::OnBotonNuevo(wxCommandEvent& event) {
	// A. Creamos la ventanita (Dialogo)
	DialogAlta* ventana = new DialogAlta(this);
	
	// B. La mostramos con ShowModal(). 
	// Esto congela la ventana de atrás hasta que el usuario decida.
	// Si el usuario presiona "Aceptar", la función devuelve wxID_OK.
	if (ventana->ShowModal() == wxID_OK) {
		
		// C. Capturamos los datos
		Productos nuevo;
		
		// Textos
		nuevo.setNombre(ventana->m_txtNombre->GetValue().c_str());
		nuevo.setProveedor(ventana->m_txtProveedor->GetValue().c_str());
		nuevo.setLaboratorio(ventana->m_txtLaboratorio->GetValue().c_str());
		
		// Números (Con protección por si escriben letras)
		long stock;
		if (!ventana->m_txtStock->GetValue().ToLong(&stock)) stock = 0;
		nuevo.setStock((int)stock);
		
		double precio;
		if (!ventana->m_txtPrecio->GetValue().ToDouble(&precio)) precio = 0.0;
		nuevo.setPrecio((float)precio);
		
		// Valores por defecto (si tu clase Producto los pide obligatorios)
		nuevo.setMiligramos(0);
		nuevo.setCantComprimidos(0);
		
		// D. Guardar en el Gestor
		if (gestor.AgregarProductoNuevo(nuevo)) {
			wxMessageBox("¡Producto creado correctamente!");
			RefrescarLista(); // Actualizamos la grilla para que aparezca
		} else {
			wxMessageBox("Error: Ya existe un producto con ese nombre.", "Error", wxICON_ERROR);
		}
	}
	
	// E. Destruimos la ventana para liberar memoria
	ventana->Destroy();
}



void Interfaz::OnDobleClickCarrito(wxListEvent& event) {
	// 1. Obtener el índice del item seleccionado en la lista visual
	long index = event.GetIndex();
	
	// Seguridad: verificar que el índice sea válido
	if (index < 0 || index >= (long)carrito.size()) return;
	
	// 2. Preguntar confirmación (Opcional, pero recomendado)
	int respuesta = wxMessageBox(
								 "¿Quitar " + carrito[index].nombre + " del carrito?", 
								 "Quitar Item", 
								 wxYES_NO | wxICON_QUESTION
								 );
	
	if (respuesta == wxYES) {
		// 3. RESTAR del Total General (¡Muy importante!)
		totalGeneral -= carrito[index].subtotal;
		
		// Evitar errores de redondeo (ej: -0.0001)
		if (totalGeneral < 0) totalGeneral = 0;
		
		// 4. BORRAR del Vector (Memoria)
		// carrito.begin() + index es la forma de decirle al vector qué posición borrar
		carrito.erase(carrito.begin() + index);
		
		// 5. Actualizar la vista
		ActualizarCarritoVisual();
	}
}




void Interfaz::OnBotonLimpiar(wxCommandEvent& event) {
	// Si ya está vacío, no hacemos nada
	if (carrito.empty()) return;
	
	// 1. Preguntar confirmación
	int respuesta = wxMessageBox(
								 "¿Estás seguro de vaciar todo el carrito?", 
								 "Limpiar Carrito", 
								 wxYES_NO | wxICON_WARNING
								 );
	
	if (respuesta == wxYES) {
		// 2. Limpiar Memoria
		carrito.clear();
		
		// 3. Resetear dinero
		totalGeneral = 0;
		
		// 4. Limpiar Vista
		ActualizarCarritoVisual();
	}
}



void Interfaz::OnDobleClickCarritoCompras(wxListEvent& event) {
	// 1. Obtener el índice del item seleccionado en la lista visual
	long index = event.GetIndex();
	
	// Seguridad: verificar que el índice sea válido
	if (index < 0 || index >= (long)carritoCompras.size()) return;
	
	// 2. Preguntar confirmación (Opcional, pero recomendado)
	int respuesta = wxMessageBox(
								 "¿Quitar " + carritoCompras[index].nombre + " del carrito?", 
								 "Quitar Item", 
								 wxYES_NO | wxICON_QUESTION
								 );
	
	if (respuesta == wxYES) {
		// 3. RESTAR del Total General (¡Muy importante!)
		totalGeneral -= carritoCompras[index].subtotal;
		
		// Evitar errores de redondeo (ej: -0.0001)
		if (totalGeneral < 0) totalGeneral = 0;
		
		// 4. BORRAR del Vector (Memoria)
		// carrito.begin() + index es la forma de decirle al vector qué posición borrar
		carritoCompras.erase(carritoCompras.begin() + index);
		
		// 5. Actualizar la vista
		ActualizarCarritoComprasVisual();
	}
}


void Interfaz::OnBotonLimpiarCarritoCompras(wxCommandEvent& event) {
	// Si ya está vacío, no hacemos nada
	if (carritoCompras.empty()) return;
	
	// 1. Preguntar confirmación
	int respuesta = wxMessageBox(
								 "¿Estás seguro de vaciar todo el carrito?", 
								 "Limpiar Carrito", 
								 wxYES_NO | wxICON_WARNING
								 );
	
	if (respuesta == wxYES) {
		// 2. Limpiar Memoria
		carritoCompras.clear();
		
		// 3. Resetear dinero
		totalGeneral = 0;
		
		// 4. Limpiar Vista
		ActualizarCarritoComprasVisual();
	}
}


void Interfaz::OnBusquedaProducto(wxCommandEvent& event) {
	// 1. Obtenemos lo que el usuario está escribiendo
	wxString texto = txtBuscadorVentas->GetValue();
	
	// 2. Llamamos a RefrescarLista pasándole ese texto
	RefrescarLista();
}


void Interfaz::OnBusquedaCompra(wxCommandEvent& event) {
	
	wxString texto = txtBuscadorCompras->GetValue();
	
	RefrescarLista(); // Al llamar a esto, leerá automáticamente lo que escribiste
}

// Y actualiza también el de Ventas para que no pase parámetros:

Interfaz::~Interfaz() {
	// Destructor vacío
}



