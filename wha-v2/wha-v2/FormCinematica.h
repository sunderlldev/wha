#pragma once
#include "GestorAudio.h"

namespace whav2 {

	using namespace System;
	using namespace System::Drawing;
	using namespace System::Windows::Forms;

	public ref class FormCinematica : public Form {
	private:
		PictureBox^ pbEscena;
		Button^ btnSaltar;
		Timer^ tmrEscena;

		GestorAudio* gestorAudio;

		array<String^>^ rutasImagenes;
		array<int>^ tiemposMs;
		String^ archivoAudioCinematica;

		int indiceActual;

		static std::string ToStdString(String^ s) {
			if (String::IsNullOrEmpty(s)) return "";
			IntPtr ptr = System::Runtime::InteropServices::Marshal::StringToHGlobalAnsi(s);
			std::string out(static_cast<const char*>(ptr.ToPointer()));
			System::Runtime::InteropServices::Marshal::FreeHGlobal(ptr);
			return out;
		}

		void LimpiarImagenActual() {
			if (pbEscena->Image != nullptr) {
				delete pbEscena->Image;
				pbEscena->Image = nullptr;
			}
		}

		void DetenerAudioCinematica() {
			if (gestorAudio != nullptr) {
				gestorAudio->detener();
			}
		}

		void IniciarAudioCinematica() {
			if (gestorAudio == nullptr || String::IsNullOrEmpty(archivoAudioCinematica)) return;

			String^ limpio = archivoAudioCinematica->Replace("/", "\\");
			if (limpio->StartsWith("audio\\", StringComparison::OrdinalIgnoreCase)) {
				limpio = limpio->Substring(6);
			}

			gestorAudio->reproducir(ToStdString(limpio), false);
		}

		void CargarEscena(int indice) {
			if (rutasImagenes == nullptr || indice >= rutasImagenes->Length) {
				tmrEscena->Stop();
				DetenerAudioCinematica();
				this->Close();
				return;
			}

			// 1. Borrar imagen anterior y poner la nueva centrada sin deformar
			LimpiarImagenActual();
			if (!String::IsNullOrEmpty(rutasImagenes[indice]) && System::IO::File::Exists(rutasImagenes[indice])) {
				pbEscena->Image = Image::FromFile(rutasImagenes[indice]);
			}

			// 2. Programar cambio a la siguiente escena
			int duracion = (tiemposMs != nullptr && indice < tiemposMs->Length && tiemposMs[indice] > 0)
				? tiemposMs[indice]
				: 3000;
			tmrEscena->Interval = duracion;
			tmrEscena->Start();
		}

		void tmrEscena_Tick(Object^ sender, EventArgs^ e) {
			tmrEscena->Stop();
			indiceActual++;
			CargarEscena(indiceActual);
		}

		void btnSaltar_Click(Object^ sender, EventArgs^ e) {
			tmrEscena->Stop();
			DetenerAudioCinematica();
			this->Close();
		}

		void FormCinematica_FormClosing(Object^ sender, FormClosingEventArgs^ e) {
			tmrEscena->Stop();
			DetenerAudioCinematica();
			LimpiarImagenActual();
			if (gestorAudio != nullptr) {
				delete gestorAudio;
				gestorAudio = nullptr;
			}
		}

	public:
		// Constructor: imágenes, tiempos (ms) y un único audio para toda la cinemática (o "" si no lleva)
		FormCinematica(array<String^>^ imgs, array<int>^ tiempos, String^ audioCinematica) {
			this->rutasImagenes = imgs;
			this->tiemposMs = tiempos;
			this->archivoAudioCinematica = audioCinematica;
			this->indiceActual = 0;
			this->gestorAudio = new GestorAudio();

			this->Text = "Cinemática - Witch Hat Atelier";
			this->ClientSize = System::Drawing::Size(800, 520);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->StartPosition = FormStartPosition::CenterParent;
			this->BackColor = Color::FromArgb(9, 14, 21);
			this->FormClosing += gcnew FormClosingEventHandler(this, &FormCinematica::FormCinematica_FormClosing);

			// Imagen más amplia al no haber subtítulos
			pbEscena = gcnew PictureBox();
			pbEscena->Location = Point(20, 20);
			pbEscena->Size = System::Drawing::Size(760, 440);
			pbEscena->SizeMode = PictureBoxSizeMode::Zoom;
			pbEscena->BackColor = Color::FromArgb(9, 14, 21);
			this->Controls->Add(pbEscena);

			btnSaltar = gcnew Button();
			btnSaltar->Text = "Saltar >>";
			btnSaltar->Location = Point(680, 472);
			btnSaltar->Size = System::Drawing::Size(100, 32);
			btnSaltar->FlatStyle = FlatStyle::Flat;
			btnSaltar->ForeColor = Color::FromArgb(214, 198, 166);
			btnSaltar->BackColor = Color::FromArgb(20, 30, 45);
			btnSaltar->Click += gcnew EventHandler(this, &FormCinematica::btnSaltar_Click);
			this->Controls->Add(btnSaltar);

			tmrEscena = gcnew Timer();
			tmrEscena->Tick += gcnew EventHandler(this, &FormCinematica::tmrEscena_Tick);

			// Arranca el audio una sola vez para toda la cinemática
			IniciarAudioCinematica();

			if (rutasImagenes != nullptr && rutasImagenes->Length > 0) {
				CargarEscena(0);
			}
		}
	};
}