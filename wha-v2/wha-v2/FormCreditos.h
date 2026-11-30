#pragma once

#include "Utilidades.h"

namespace whav2 {

	using namespace System;
	using namespace System::Drawing;
	using namespace System::Drawing::Drawing2D;
	using namespace System::Windows::Forms;

	public ref class FormCreditos : public Form {
	private:
		Button^ btnCerrar;
		Panel^ pnlContenedor;
		Panel^ pnlCardJuan;
		Panel^ pnlCardKiana;
		Panel^ pnlAvatarJuan;
		Panel^ pnlAvatarKiana;
		Bitmap^ bmpJuan;
		Bitmap^ bmpKiana;

		Label^ CrearLabel(Control^ padre, String^ texto, int x, int y, int ancho, int alto, float tam, FontStyle estilo, Color color, ContentAlignment alineacion) {
			Label^ lbl = gcnew Label();
			lbl->Text = texto;
			lbl->Font = gcnew System::Drawing::Font("Segoe UI", tam, estilo);
			lbl->ForeColor = color;
			lbl->BackColor = Color::Transparent;
			lbl->Location = Point(x, y);
			lbl->Size = System::Drawing::Size(ancho, alto);
			lbl->TextAlign = alineacion;
			padre->Controls->Add(lbl);
			return lbl;
		}

		static void DibujarAvatarPixel(Graphics^ g, int w, int h, Bitmap^ bmp) {
			g->SmoothingMode = SmoothingMode::None;
			g->InterpolationMode = InterpolationMode::NearestNeighbor;
			g->PixelOffsetMode = PixelOffsetMode::Half;

			// Sombra suave bajo los pies + marco interior sutil estilo FormPersonajes
			Pen^ pInt = gcnew Pen(Color::FromArgb(42, 58, 78), 1.0f);
			g->DrawRectangle(pInt, 2, 2, w - 5, h - 5);
			delete pInt;

			SolidBrush^ sombra = gcnew SolidBrush(Color::FromArgb(105, 4, 7, 12));
			g->FillEllipse(sombra, w / 2 - 38, h - 22, 76, 12);
			delete sombra;

			if (bmp != nullptr && bmp->Width > 0 && bmp->Height > 0) {
				int esc = Math::Max(1, Math::Min((w - 24) / bmp->Width, (h - 20) / bmp->Height));
				int dw = bmp->Width * esc;
				int dh = bmp->Height * esc;
				int dx = (w - dw) / 2;
				int dy = h - dh - 14;
				g->DrawImage(bmp, Rectangle(dx, dy, dw, dh), Rectangle(0, 0, bmp->Width, bmp->Height), GraphicsUnit::Pixel);
			}
		}

		void pnlCard_Paint(Object^ sender, PaintEventArgs^ e) {
			Panel^ p = safe_cast<Panel^>(sender);
			Pen^ borde = gcnew Pen(Color::FromArgb(115, 214, 198, 166), 1.0f);
			e->Graphics->DrawRectangle(borde, 0, 0, p->Width - 1, p->Height - 1);
			delete borde;
		}

		void pnlAvatarJuan_Paint(Object^ sender, PaintEventArgs^ e) {
			DibujarAvatarPixel(e->Graphics, pnlAvatarJuan->Width, pnlAvatarJuan->Height, bmpJuan);
		}

		void pnlAvatarKiana_Paint(Object^ sender, PaintEventArgs^ e) {
			DibujarAvatarPixel(e->Graphics, pnlAvatarKiana->Width, pnlAvatarKiana->Height, bmpKiana);
		}

		Panel^ CrearTarjetaCreador(int x, int y, int w, int h, String^ nombre, String^ codigo, bool esKiana) {
			Panel^ card = gcnew Panel();
			card->Location = Point(x, y);
			card->Size = System::Drawing::Size(w, h);
			card->BackColor = Color::FromArgb(14, 22, 33);
			card->Paint += gcnew PaintEventHandler(this, &FormCreditos::pnlCard_Paint);
			pnlContenedor->Controls->Add(card);

			CrearLabel(card, nombre, 6, 8, w - 12, 20, 9.2f, FontStyle::Bold, Color::FromArgb(245, 238, 220), ContentAlignment::MiddleCenter);
			CrearLabel(card, codigo, 6, 28, w - 12, 16, 8.5f, FontStyle::Regular, Color::FromArgb(156, 184, 210), ContentAlignment::MiddleCenter);

			Panel^ avatar = gcnew Panel();
			avatar->Location = Point(8, 48);
			avatar->Size = System::Drawing::Size(w - 16, h - 56);
			avatar->BackColor = Color::FromArgb(11, 18, 28);
			if (esKiana) {
				pnlAvatarKiana = avatar;
				avatar->Paint += gcnew PaintEventHandler(this, &FormCreditos::pnlAvatarKiana_Paint);
			}
			else {
				pnlAvatarJuan = avatar;
				avatar->Paint += gcnew PaintEventHandler(this, &FormCreditos::pnlAvatarJuan_Paint);
			}
			card->Controls->Add(avatar);
			return card;
		}

		void btnCerrar_Click(Object^ sender, EventArgs^ e) {
			this->Close();
		}

		void FormCreditos_KeyDown(Object^ sender, KeyEventArgs^ e) {
			if (e->KeyCode == Keys::Escape || e->KeyCode == Keys::Enter || e->KeyCode == Keys::Space) {
				e->Handled = true;
				e->SuppressKeyPress = true;
				this->Close();
			}
		}

	public:
		FormCreditos() {
			this->Text = "Créditos - Witch Hat Atelier";
			this->ClientSize = System::Drawing::Size(640, 532);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->StartPosition = FormStartPosition::CenterParent;
			this->BackColor = Color::FromArgb(9, 14, 21);
			this->KeyPreview = true;
			this->KeyDown += gcnew KeyEventHandler(this, &FormCreditos::FormCreditos_KeyDown);

			bmpJuan = CargarRetratoPersonajeComun("Dagda");
			bmpKiana = CargarRetratoPersonajeComun("Qifrey");

			pnlContenedor = gcnew Panel();
			pnlContenedor->Location = Point(15, 15);
			pnlContenedor->Size = System::Drawing::Size(610, 502);
			pnlContenedor->BackColor = Color::FromArgb(10, 16, 24);
			pnlContenedor->BorderStyle = BorderStyle::None;
			this->Controls->Add(pnlContenedor);

			CrearLabel(pnlContenedor, "CRÉDITOS", 28, 16, 554, 34, 17.0f, FontStyle::Bold, Color::FromArgb(214, 198, 166), ContentAlignment::MiddleLeft);

			Panel^ linea = gcnew Panel();
			linea->Location = Point(28, 56);
			linea->Size = System::Drawing::Size(554, 1);
			linea->BackColor = Color::FromArgb(70, 214, 198, 166);
			pnlContenedor->Controls->Add(linea);

			Color colorSeccion = Color::FromArgb(214, 198, 166);
			Color colorTexto = Color::FromArgb(242, 245, 248);

			CrearLabel(pnlContenedor, "CREADORES:", 28, 70, 554, 22, 10.5f, FontStyle::Bold, colorSeccion, ContentAlignment::MiddleLeft);

			pnlCardJuan = CrearTarjetaCreador(28, 98, 270, 214, "Juan José Blas Cáceres", "(U20261B980)", false);
			pnlCardKiana = CrearTarjetaCreador(312, 98, 270, 214, "Kiana Valentina Arancibia Romero", "(U202619105)", true);

			CrearLabel(pnlContenedor, "OBRA ORIGINAL:", 28, 328, 554, 22, 10.5f, FontStyle::Bold, colorSeccion, ContentAlignment::MiddleLeft);
			CrearLabel(pnlContenedor, "•  'Witch Hat Atelier' (Tongari Bōshi no Atorie)", 42, 352, 540, 22, 10.5f, FontStyle::Regular, colorTexto, ContentAlignment::MiddleLeft);

			CrearLabel(pnlContenedor, "PROFESOR DE CURSO:", 28, 386, 554, 22, 10.5f, FontStyle::Bold, colorSeccion, ContentAlignment::MiddleLeft);
			CrearLabel(pnlContenedor, "•  Luis Alberto Raymundo Chacaltana", 42, 410, 540, 22, 10.5f, FontStyle::Regular, colorTexto, ContentAlignment::MiddleLeft);

			btnCerrar = gcnew Button();
			btnCerrar->Text = "Cerrar";
			btnCerrar->Font = gcnew System::Drawing::Font("Segoe UI", 10, FontStyle::Bold);
			btnCerrar->ForeColor = Color::FromArgb(230, 238, 248);
			btnCerrar->BackColor = Color::FromArgb(18, 27, 38);
			btnCerrar->FlatStyle = FlatStyle::Flat;
			btnCerrar->FlatAppearance->BorderSize = 0;
			btnCerrar->FlatAppearance->MouseOverBackColor = Color::FromArgb(28, 40, 54);
			btnCerrar->Cursor = Cursors::Hand;
			btnCerrar->Location = Point(235, 448);
			btnCerrar->Size = System::Drawing::Size(140, 38);
			btnCerrar->Click += gcnew EventHandler(this, &FormCreditos::btnCerrar_Click);
			pnlContenedor->Controls->Add(btnCerrar);
			this->ActiveControl = btnCerrar;
		}

		~FormCreditos() {
			if (bmpJuan != nullptr) {
				delete bmpJuan;
				bmpJuan = nullptr;
			}
			if (bmpKiana != nullptr) {
				delete bmpKiana;
				bmpKiana = nullptr;
			}
		}
	};
}
