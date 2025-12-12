#ifndef PRODUCTOS_H
#define PRODUCTOS_H
#include <string>
using namespace std;

class Productos {
public:
	Productos();
	
	Productos(char n[30], char pro[30], char lab[30], int mil, int c_c, float pre);//probar que esta pasando aca
	
	void MostrarProducto() const;
	
	void RestarStock(int CantVend);
	
	float CalcularPrecioTotal(int CantVend);
	
	void ReponerStock(int CantComprada);
	
	const char* getNombre() const;
	
	const int getStock()const;
	
	const float getPrecio()const;
	
	const char* getProveedor()const;
	
	const char* getLaboratorio()const;
	
	const int getMiligramos()const;
	
	const int getCantComprimidos()const;
	
	void setNombre(const char* n);
	
	void setProveedor(const char* p);
	
	void setLaboratorio(const char* l);
	
	void setPrecio(float p);
	
	void setStock(int s);
	
	void setMiligramos(int m);
	
	void setCantComprimidos(int c);
	
	~Productos();
	
private:
	char nombre[30], proveedor[30], laboratorio[30];
	int miligramos, cantComprimidos, stock;
	float precio;
	
};

#endif

