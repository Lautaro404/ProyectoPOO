#include <wx/image.h>
#include "Application.h"
#include "Interfaz.h"

IMPLEMENT_APP(Application)

bool Application::OnInit() {
	wxInitAllImageHandlers();
	Interfaz *win = new Interfaz(nullptr);
	win->Show();
	return true;
}

