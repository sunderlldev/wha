#pragma once

#include "Utilidades.h"
#include "Ranking.h"

namespace whav2 {

	using namespace System;
	using namespace System::Drawing;
	using namespace System::Windows::Forms;
	using namespace System::IO;

	public ref class FormReflexion : public Form {
	private:
		Label^ lblTitulo;
		Label^ lblPregunta;
		TextBox^ txtRespuesta;
		TextBox^ txtNombre;
		Button^ btnGuardar;
		Panel^ pnlContenedor;
		int puntajeN1;
		int puntajeN2;
		int puntajeN3;
		int puntajeTotal;

		void btnGuardar_Click(Object^ sender, EventArgs^ e) {
			if (txtRespuesta->Text->Trim()->Length < 10) {
				MessageBox::Show("Por favor escribe tu reflexión sobre los tres personajes antes de continuar.", "Witch Hat Atelier", MessageBoxButtons::OK, MessageBoxIcon::Information);
				txtRespuesta->Focus();
				return;
			}
			String^ nombreLimpio = txtNombre->Text->Replace("\r", " ")->Replace("\n", " ")->Trim();
			if (nombreLimpio->Length < 1) {
				MessageBox::Show("Por favor ingresa tu nombre para registrarlo en el ranking local.", "Witch Hat Atelier", MessageBoxButtons::OK, MessageBoxIcon::Information);
				txtNombre->Focus();
				return;
			}
			StreamWriter^ sw = nullptr;
			try {
				String^ rutaRef = ObtenerRutaGuardadoComun("reflexion_final.txt");
				sw = gcnew StreamWriter(rutaRef, false, System::Text::Encoding::UTF8);
				sw->WriteLine("=== REFLEXIÓN FINAL - WITCH HAT ATELIER ===");
				sw->WriteLine("Fecha: " + DateTime::Now.ToString("dd/MM/yyyy HH:mm:ss"));
				sw->WriteLine("Aprendiz: " + nombreLimpio);
				sw->WriteLine("Puntaje Total: " + puntajeTotal.ToString() + " pts (N1: " + puntajeN1.ToString() + " | N2: " + puntajeN2.ToString() + " | N3: " + puntajeN3.ToString() + ")");
				sw->WriteLine();
				sw->WriteLine("Pregunta: ¿Con cuál de las tres perspectivas te sentiste más identificado y cómo cambió tu interpretación de los hechos?");
				sw->WriteLine();
				sw->WriteLine("Respuesta del Jugador:");
				sw->WriteLine(txtRespuesta->Text);
				sw->Close();
				sw = nullptr;

				GuardarRegistroRankingBinario(nombreLimpio, puntajeTotal);

				MessageBox::Show("¡Tu reflexión y tu puntaje (" + puntajeTotal.ToString() + " pts) se han guardado exitosamente!\n\nYa puedes ver tu puesto en el Leaderboard.", "Fin de la Historia", MessageBoxButtons::OK, MessageBoxIcon::Information);
				this->Close();
			}
			catch (Exception^ ex) {
				if (sw != nullptr) sw->Close();
				MessageBox::Show("Error al guardar: " + ex->Message, "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
			}
		}

		void InicializarControles(int p1, int p2, int p3) {
			puntajeN1 = p1;
			puntajeN2 = p2;
			puntajeN3 = p3;
			puntajeTotal = puntajeN1 + puntajeN2 + puntajeN3;

			this->Text = "Reflexión Final - Witch Hat Atelier";
			this->ClientSize = System::Drawing::Size(720, 540);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->StartPosition = FormStartPosition::CenterParent;
			this->BackColor = Color::FromArgb(14, 20, 31);

			pnlContenedor = gcnew Panel();
			pnlContenedor->Location = Point(15, 15);
			pnlContenedor->Size = System::Drawing::Size(690, 510);
			pnlContenedor->BackColor = Color::FromArgb(21, 29, 44);
			pnlContenedor->BorderStyle = BorderStyle::FixedSingle;
			this->Controls->Add(pnlContenedor);

			lblTitulo = gcnew Label();
			lblTitulo->Text = "Reflexión Final de la Historia";
			lblTitulo->Font = gcnew System::Drawing::Font("Segoe UI", 14, FontStyle::Bold);
			lblTitulo->ForeColor = Color::FromArgb(235, 195, 105);
			lblTitulo->Location = Point(20, 14);
			lblTitulo->Size = System::Drawing::Size(650, 28);
			lblTitulo->TextAlign = ContentAlignment::MiddleCenter;
			pnlContenedor->Controls->Add(lblTitulo);

			lblPregunta = gcnew Label();
			lblPregunta->Text =
				"Has recorrido los tres niveles y experimentado la historia a través de tres miradas distintas:\n"
				"1. Coco: La inocencia, el asombro y el peso de un secreto mágico no elegido.\n"
				"2. Tartah: La perseverancia del habitante común que lucha contra sus propias limitaciones físicas.\n"
				"3. Coustas: El dolor desgarrador ante la pérdida y la tentación de cruzar líneas morales por esperanza.\n\n"
				"¿Con cuál de estos tres personajes te sentiste más identificado y de qué manera cambió tu lectura de los hechos al pasar de una perspectiva a otra?";
			lblPregunta->Font = gcnew System::Drawing::Font("Segoe UI", 9.5f, FontStyle::Regular);
			lblPregunta->ForeColor = Color::FromArgb(200, 215, 235);
			lblPregunta->Location = Point(25, 46);
			lblPregunta->Size = System::Drawing::Size(640, 144);
			pnlContenedor->Controls->Add(lblPregunta);

			Label^ lblReflexionCampo = gcnew Label();
			lblReflexionCampo->Text = "Tu reflexión:";
			lblReflexionCampo->Font = gcnew System::Drawing::Font("Segoe UI", 9.5f, FontStyle::Bold);
			lblReflexionCampo->ForeColor = Color::FromArgb(214, 198, 166);
			lblReflexionCampo->Location = Point(25, 196);
			lblReflexionCampo->Size = System::Drawing::Size(415, 20);
			pnlContenedor->Controls->Add(lblReflexionCampo);

			Label^ lblNombreCampo = gcnew Label();
			lblNombreCampo->Text = "Tu nombre (Leaderboard):";
			lblNombreCampo->Font = gcnew System::Drawing::Font("Segoe UI", 9.5f, FontStyle::Bold);
			lblNombreCampo->ForeColor = Color::FromArgb(214, 198, 166);
			lblNombreCampo->Location = Point(456, 196);
			lblNombreCampo->Size = System::Drawing::Size(209, 20);
			pnlContenedor->Controls->Add(lblNombreCampo);

			txtRespuesta = gcnew TextBox();
			txtRespuesta->Multiline = true;
			txtRespuesta->ScrollBars = ScrollBars::Vertical;
			txtRespuesta->BackColor = Color::FromArgb(14, 20, 31);
			txtRespuesta->ForeColor = Color::FromArgb(240, 246, 252);
			txtRespuesta->Font = gcnew System::Drawing::Font("Segoe UI", 10, FontStyle::Regular);
			txtRespuesta->Location = Point(25, 220);
			txtRespuesta->Size = System::Drawing::Size(415, 210);
			txtRespuesta->BorderStyle = BorderStyle::FixedSingle;
			pnlContenedor->Controls->Add(txtRespuesta);

			txtNombre = gcnew TextBox();
			txtNombre->Multiline = true;
			txtNombre->WordWrap = false;
			txtNombre->MaxLength = 24;
			txtNombre->BackColor = Color::FromArgb(14, 20, 31);
			txtNombre->ForeColor = Color::FromArgb(240, 246, 252);
			txtNombre->Font = gcnew System::Drawing::Font("Segoe UI", 11, FontStyle::Bold);
			txtNombre->Location = Point(456, 220);
			txtNombre->Size = System::Drawing::Size(209, 44);
			txtNombre->BorderStyle = BorderStyle::FixedSingle;
			pnlContenedor->Controls->Add(txtNombre);

			Panel^ pnlPuntaje = gcnew Panel();
			pnlPuntaje->Location = Point(456, 276);
			pnlPuntaje->Size = System::Drawing::Size(209, 154);
			pnlPuntaje->BackColor = Color::FromArgb(14, 20, 31);
			pnlPuntaje->BorderStyle = BorderStyle::FixedSingle;
			pnlContenedor->Controls->Add(pnlPuntaje);

			Label^ lblTitPts = gcnew Label();
			lblTitPts->Text = "PUNTAJE TOTAL";
			lblTitPts->Font = gcnew System::Drawing::Font("Segoe UI", 9.0f, FontStyle::Bold);
			lblTitPts->ForeColor = Color::FromArgb(214, 198, 166);
			lblTitPts->Location = Point(10, 12);
			lblTitPts->Size = System::Drawing::Size(187, 20);
			lblTitPts->TextAlign = ContentAlignment::MiddleCenter;
			pnlPuntaje->Controls->Add(lblTitPts);

			Label^ lblValPts = gcnew Label();
			lblValPts->Text = puntajeTotal.ToString() + " pts";
			lblValPts->Font = gcnew System::Drawing::Font("Segoe UI", 17.0f, FontStyle::Bold);
			lblValPts->ForeColor = Color::FromArgb(235, 195, 105);
			lblValPts->Location = Point(10, 34);
			lblValPts->Size = System::Drawing::Size(187, 36);
			lblValPts->TextAlign = ContentAlignment::MiddleCenter;
			pnlPuntaje->Controls->Add(lblValPts);

			Label^ lblDesglose = gcnew Label();
			lblDesglose->Text =
				"Nivel 1: " + puntajeN1.ToString() + " pts\n" +
				"Nivel 2: " + puntajeN2.ToString() + " pts\n" +
				"Nivel 3: " + puntajeN3.ToString() + " pts";
			lblDesglose->Font = gcnew System::Drawing::Font("Segoe UI", 9.0f, FontStyle::Regular);
			lblDesglose->ForeColor = Color::FromArgb(176, 192, 212);
			lblDesglose->Location = Point(12, 76);
			lblDesglose->Size = System::Drawing::Size(183, 66);
			lblDesglose->TextAlign = ContentAlignment::MiddleCenter;
			pnlPuntaje->Controls->Add(lblDesglose);

			btnGuardar = gcnew Button();
			btnGuardar->Text = "Guardar Reflexión y Ranking";
			btnGuardar->Font = gcnew System::Drawing::Font("Segoe UI", 10, FontStyle::Bold);
			btnGuardar->ForeColor = Color::FromArgb(240, 246, 252);
			btnGuardar->BackColor = Color::FromArgb(38, 70, 52);
			btnGuardar->FlatStyle = FlatStyle::Flat;
			btnGuardar->Cursor = Cursors::Hand;
			btnGuardar->Location = Point(215, 446);
			btnGuardar->Size = System::Drawing::Size(260, 40);
			btnGuardar->Click += gcnew EventHandler(this, &FormReflexion::btnGuardar_Click);
			pnlContenedor->Controls->Add(btnGuardar);
		}

	public:
		FormReflexion() {
			InicializarControles(0, 0, 0);
		}

		FormReflexion(int puntN1, int puntN2, int puntN3) {
			InicializarControles(puntN1, puntN2, puntN3);
		}

		~FormReflexion() {}
	};
}
