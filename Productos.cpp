#include "Productos.h"
#include <string>
#include <iostream>
#include <cstring>
using namespace std;

Productos::Productos() {
	
}

Productos::Productos(char n[30], char pro[30], char lab[30], int mil, int c_c, float pre){
	strcpy(nombre, n);
	strcpy(proveedor, pro);
	strcpy(laboratorio, lab);
	miligramos = mil;
	cantComprimidos = c_c;
	precio = pre;
	stock = 50;
}

void Productos::MostrarProducto() const{
	cout << "Nombre: "<<nombre<<endl;
	cout<< "Proveedor: "<<proveedor<<endl;
	cout<<"Laboratorio: "<<laboratorio<<endl;
	cout<<"Miligramos: "<<miligramos<<endl;
	cout<<"Comprimidos: "<<cantComprimidos<<endl;
	cout<<"Precio: "<<precio<<endl;
}

void Productos::RestarStock(int CantVend){
	if(CantVend>stock){
		cout<<"No hay Stock suficiente"<<endl;
	}else{
		stock=stock-CantVend;
	}
}

void Productos::ReponerStock(int CantComprada){
	stock=stock+CantComprada;
}

float Productos::CalcularPrecioTotal(int CantVend){
	return precio*CantVend;
}

const char* Productos::getNombre()const{
	return nombre;
}

const int Productos::getStock()const{
	return stock;
}

const float Productos::getPrecio() const{
	return precio;
}

const char* Productos::getLaboratorio()const{
	return laboratorio;
}

const char* Productos::getProveedor()const{
	return proveedor;
}

const int Productos::getMiligramos()const{
	return miligramos;
}

const int Productos::getCantComprimidos()const{
	return cantComprimidos;
}

void Productos::setNombre(const char* n) {
	strncpy(nombre, n, 30); // Asegúrate que 30 sea el tamaño de tu char[]
}

void Productos::setProveedor(const char* p) {
	strncpy(proveedor, p, 30); 
}

void Productos::setLaboratorio(const char* l) {
	strncpy(laboratorio, l, 30);
}

void Productos::setPrecio(float p) {
	precio = p; // O el nombre de tu variable privada (ej: precioVenta)
}

void Productos::setStock(int s) {
	stock = s; // O el nombre de tu variable privada (ej: cantidad)
}

// Opcionales (si tu clase no tiene estas variables, no pongas estos métodos)
void Productos::setMiligramos(int m) {
	miligramos = m;
}

void Productos::setCantComprimidos(int c) {
	cantComprimidos = c;
}

Productos::~Productos() {
	
}

