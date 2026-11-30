#pragma once

#include <vector>
#include "Ranking.h"

namespace whav2 {

	using namespace System;
	using namespace System::Drawing;
	using namespace System::Drawing::Drawing2D;
	using namespace System::Windows::Forms;

	public ref class FormLeaderboard : public Form {
	private:
		ListBox^ lstRanking;
		Button^ btnCerrar;
		Label^ lblResumen;
		std::vector<RegistroRanking>* registros;

		void lstRanking_DrawItem(Object^ sender, DrawItemEventArgs^ e) {
			if (e->Index < 0 || registros == nullptr || e->Index >= (int)registros->size()) return;

			Graphics^ g = e->Graphics;
			bool esPar = (e->Index % 2 == 0);
			Color fondo = ((e->State & DrawItemState::Selected) == DrawItemState::Selected)
				? Color::FromArgb(30, 44, 62)
				: (esPar ? Color::FromArgb(12, 18, 27) : Color::FromArgb(16, 23, 34));

			SolidBrush^ bFondo = gcnew SolidBrush(fondo);
			g->FillRectangle(bFondo, e->Bounds);
			delete bFondo;

			const RegistroRanking& reg = (*registros)[e->Index];
			Color colPos = Color::FromArgb(170, 184, 202);
			if (e->Index == 0) colPos = Color::FromArgb(235, 195, 105);
			else if (e->Index == 1) colPos = Color::FromArgb(214, 222, 232);
			else if (e->Index == 2) colPos = Color::FromArgb(214, 162, 118);

			Color colNombre = (e->Index == 0) ? Color::FromArgb(245, 228, 176) : Color::FromArgb(228, 234, 242);

			System::Drawing::Font^ fPos = gcnew System::Drawing::Font("Segoe UI", 10.0f, FontStyle::Bold);
			System::Drawing::Font^ fNombre = gcnew System::Drawing::Font("Segoe UI", 10.0f, (e->Index < 3) ? FontStyle::Bold : FontStyle::Regular);
			System::Drawing::Font^ fPts = gcnew System::Drawing::Font("Segoe UI", 10.0f, FontStyle::Bold);

			SolidBrush^ bPos = gcnew SolidBrush(colPos);
			SolidBrush^ bNom = gcnew SolidBrush(colNombre);
			SolidBrush^ bPts = gcnew SolidBrush(Color::FromArgb(235, 195, 105));

			StringFormat^ fmtIzq = gcnew StringFormat();
			fmtIzq->Alignment = StringAlignment::Near;
			fmtIzq->LineAlignment = StringAlignment::Center;
			fmtIzq->Trimming = StringTrimming::EllipsisCharacter;

			StringFormat^ fmtDer = gcnew StringFormat();
			fmtDer->Alignment = StringAlignment::Far;
			fmtDer->LineAlignment = StringAlignment::Center;

			Rectangle rPos(e->Bounds.Left + 10, e->Bounds.Top, 48, e->Bounds.Height);
			Rectangle rNom(e->Bounds.Left + 62, e->Bounds.Top, e->Bounds.Width - 186, e->Bounds.Height);
			Rectangle rPts(e->Bounds.Right - 120, e->Bounds.Top, 108, e->Bounds.Height);

			g->DrawString("#" + (e->Index + 1).ToString(), fPos, bPos, rPos, fmtIzq);
			g->DrawString(ToManaged(reg.nombre), fNombre, bNom, rNom, fmtIzq);
			g->DrawString(reg.puntaje.ToString() + " pts", fPts, bPts, rPts, fmtDer);

			delete fmtIzq;
			delete fmtDer;
			delete bPos;
			delete bNom;
			delete bPts;
			delete fPos;
			delete fNombre;
			delete fPts;
		}

		void btnCerrar_Click(Object^ sender, EventArgs^ e) {
			this->Close();
		}

	protected:
		virtual void OnPaint(PaintEventArgs^ e) override {
			Form::OnPaint(e);
			Graphics^ g = e->Graphics;
			g->SmoothingMode = SmoothingMode::None;

			SolidBrush^ bg = gcnew SolidBrush(Color::FromArgb(255, 12, 17, 25));
			g->FillRectangle(bg, this->ClientRectangle);
			delete bg;

			SolidBrush^ caja = gcnew SolidBrush(Color::FromArgb(255, 18, 25, 36));
			g->FillRectangle(caja, 20, 20, 500, 410);
			delete caja;

			Pen^ bordeExt = gcnew Pen(Color::FromArgb(255, 214, 198, 166), 2.0f);
			Pen^ bordeInt = gcnew Pen(Color::FromArgb(255, 58, 72, 92), 2.0f);
			g->DrawRectangle(bordeExt, 20, 20, 500, 410);
			g->DrawRectangle(bordeInt, 26, 26, 488, 398);
			delete bordeExt;
			delete bordeInt;

			SolidBrush^ pxEsquina = gcnew SolidBrush(Color::FromArgb(255, 214, 198, 166));
			g->FillRectangle(pxEsquina, 18, 18, 6, 6);
			g->FillRectangle(pxEsquina, 516, 18, 6, 6);
			g->FillRectangle(pxEsquina, 18, 426, 6, 6);
			g->FillRectangle(pxEsquina, 516, 426, 6, 6);
			delete pxEsquina;
		}

	public:
		FormLeaderboard() {
			registros = new std::vector<RegistroRanking>();
			LeerRankingBinario(*registros);

			this->Text = "Leaderboard - Witch Hat Atelier";
			this->ClientSize = System::Drawing::Size(540, 450);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->StartPosition = FormStartPosition::CenterParent;
			this->BackColor = Color::FromArgb(12, 17, 25);
			this->DoubleBuffered = true;

			Label^ lblTitulo = gcnew Label();
			lblTitulo->Text = "LEADERBOARD";
			lblTitulo->Font = gcnew System::Drawing::Font("Segoe UI", 15.0f, FontStyle::Bold);
			lblTitulo->ForeColor = Color::FromArgb(235, 195, 105);
			lblTitulo->BackColor = Color::FromArgb(18, 25, 36);
			lblTitulo->Location = Point(36, 36);
			lblTitulo->Size = System::Drawing::Size(468, 30);
			lblTitulo->TextAlign = ContentAlignment::MiddleCenter;
			this->Controls->Add(lblTitulo);

			lblResumen = gcnew Label();
			lblResumen->Text = registros->empty()
				? "Sin puntajes registrados todavía"
				: ("Top de aprendices registrados (" + ((int)registros->size()).ToString() + ")");
			lblResumen->Font = gcnew System::Drawing::Font("Segoe UI", 9.5f, FontStyle::Regular);
			lblResumen->ForeColor = Color::FromArgb(170, 184, 202);
			lblResumen->BackColor = Color::FromArgb(18, 25, 36);
			lblResumen->Location = Point(36, 68);
			lblResumen->Size = System::Drawing::Size(468, 22);
			lblResumen->TextAlign = ContentAlignment::MiddleCenter;
			this->Controls->Add(lblResumen);

			Panel^ pnlEncabezado = gcnew Panel();
			pnlEncabezado->Location = Point(38, 100);
			pnlEncabezado->Size = System::Drawing::Size(464, 28);
			pnlEncabezado->BackColor = Color::FromArgb(26, 36, 52);
			this->Controls->Add(pnlEncabezado);

			Label^ lblColPos = gcnew Label();
			lblColPos->Text = "PUESTO";
			lblColPos->Font = gcnew System::Drawing::Font("Segoe UI", 8.5f, FontStyle::Bold);
			lblColPos->ForeColor = Color::FromArgb(214, 198, 166);
			lblColPos->Location = Point(8, 0);
			lblColPos->Size = System::Drawing::Size(54, 28);
			lblColPos->TextAlign = ContentAlignment::MiddleLeft;
			pnlEncabezado->Controls->Add(lblColPos);

			Label^ lblColNom = gcnew Label();
			lblColNom->Text = "APRENDIZ";
			lblColNom->Font = gcnew System::Drawing::Font("Segoe UI", 8.5f, FontStyle::Bold);
			lblColNom->ForeColor = Color::FromArgb(214, 198, 166);
			lblColNom->Location = Point(62, 0);
			lblColNom->Size = System::Drawing::Size(260, 28);
			lblColNom->TextAlign = ContentAlignment::MiddleLeft;
			pnlEncabezado->Controls->Add(lblColNom);

			Label^ lblColPts = gcnew Label();
			lblColPts->Text = "PUNTAJE TOTAL";
			lblColPts->Font = gcnew System::Drawing::Font("Segoe UI", 8.5f, FontStyle::Bold);
			lblColPts->ForeColor = Color::FromArgb(214, 198, 166);
			lblColPts->Location = Point(332, 0);
			lblColPts->Size = System::Drawing::Size(120, 28);
			lblColPts->TextAlign = ContentAlignment::MiddleRight;
			pnlEncabezado->Controls->Add(lblColPts);

			lstRanking = gcnew ListBox();
			lstRanking->Location = Point(38, 128);
			lstRanking->Size = System::Drawing::Size(464, 232);
			lstRanking->BackColor = Color::FromArgb(12, 18, 27);
			lstRanking->ForeColor = Color::FromArgb(236, 228, 194);
			lstRanking->BorderStyle = BorderStyle::FixedSingle;
			lstRanking->ItemHeight = 28;
			lstRanking->DrawMode = DrawMode::OwnerDrawFixed;
			lstRanking->DrawItem += gcnew DrawItemEventHandler(this, &FormLeaderboard::lstRanking_DrawItem);
			this->Controls->Add(lstRanking);

			if (registros->empty()) {
				lstRanking->Visible = false;
				Label^ lblVacio = gcnew Label();
				lblVacio->Text = "Sin registros todavía.\nFinaliza el juego tras superar el Nivel 3\npara entrar en el ranking.";
				lblVacio->Font = gcnew System::Drawing::Font("Segoe UI", 10.5f, FontStyle::Regular);
				lblVacio->ForeColor = Color::FromArgb(170, 184, 202);
				lblVacio->BackColor = Color::FromArgb(12, 18, 27);
				lblVacio->BorderStyle = BorderStyle::FixedSingle;
				lblVacio->Location = Point(38, 128);
				lblVacio->Size = System::Drawing::Size(464, 232);
				lblVacio->TextAlign = ContentAlignment::MiddleCenter;
				this->Controls->Add(lblVacio);
			}
			else {
				for (size_t i = 0; i < registros->size(); i++) {
					lstRanking->Items->Add((int)i);
				}
			}

			btnCerrar = gcnew Button();
			btnCerrar->Text = "Cerrar";
			btnCerrar->Font = gcnew System::Drawing::Font("Segoe UI", 10.0f, FontStyle::Bold);
			btnCerrar->ForeColor = Color::FromArgb(236, 224, 196);
			btnCerrar->BackColor = Color::FromArgb(26, 36, 52);
			btnCerrar->FlatStyle = FlatStyle::Flat;
			btnCerrar->FlatAppearance->BorderSize = 1;
			btnCerrar->FlatAppearance->BorderColor = Color::FromArgb(140, 128, 104);
			btnCerrar->FlatAppearance->MouseOverBackColor = Color::FromArgb(36, 50, 70);
			btnCerrar->Cursor = Cursors::Hand;
			btnCerrar->Location = Point(195, 376);
			btnCerrar->Size = System::Drawing::Size(150, 36);
			btnCerrar->Click += gcnew EventHandler(this, &FormLeaderboard::btnCerrar_Click);
			this->Controls->Add(btnCerrar);
		}

		~FormLeaderboard() {
			if (registros != nullptr) {
				delete registros;
				registros = nullptr;
			}
		}
	};
}
