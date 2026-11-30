#pragma once

#include <fstream>
#include <vector>
#include <cstring>
#include "Utilidades.h"

typedef struct {
	char nombre[32];
	int puntaje;
} RegistroRanking;

static void OrdenarRankingDesc(std::vector<RegistroRanking>& lista) {
	for (size_t i = 0; i < lista.size(); i++) {
		for (size_t j = i + 1; j < lista.size(); j++) {
			if (lista[j].puntaje > lista[i].puntaje) {
				RegistroRanking aux = lista[i];
				lista[i] = lista[j];
				lista[j] = aux;
			}
		}
	}
}

static void LeerRankingBinario(std::vector<RegistroRanking>& lista) {
	lista.clear();
	std::string ruta = ObtenerRutaGuardadoStdComun("ranking.dat");
	std::ifstream archivo(ruta.c_str(), std::ios::in | std::ios::binary);
	if (!archivo.is_open()) return;

	RegistroRanking reg;
	while (archivo.read((char*)&reg, sizeof(RegistroRanking))) {
		reg.nombre[31] = '\0';
		lista.push_back(reg);
	}
	archivo.close();
	OrdenarRankingDesc(lista);
}

static void GuardarRegistroRankingBinario(System::String^ nombreUsuario, int puntajeTotal) {
	std::vector<RegistroRanking> lista;
	LeerRankingBinario(lista);

	RegistroRanking nuevo;
	std::memset(&nuevo, 0, sizeof(RegistroRanking));
	System::String^ limpio = (nombreUsuario != nullptr) ? nombreUsuario->Trim() : "";
	if (limpio->Length == 0) limpio = "Aprendiz";

	array<System::Byte>^ bytes = System::Text::Encoding::UTF8->GetBytes(limpio);
	int idx = 0;
	int truncado = 0;
	for (int i = 0; i < bytes->Length; i++) {
		char b = (char)bytes[i];
		if (b == '\r' || b == '\n') continue;
		if (idx >= 31) {
			truncado = 1;
			break;
		}
		nuevo.nombre[idx++] = b;
	}
	if (truncado) {
		while (idx > 0 && ((unsigned char)nuevo.nombre[idx - 1] & 0xC0) == 0x80) idx--;
		if (idx > 0 && ((unsigned char)nuevo.nombre[idx - 1] & 0xC0) == 0xC0) idx--;
	}
	nuevo.nombre[idx] = '\0';
	nuevo.puntaje = puntajeTotal;

	lista.push_back(nuevo);
	OrdenarRankingDesc(lista);

	std::string ruta = ObtenerRutaGuardadoStdComun("ranking.dat");
	std::ofstream archivo(ruta.c_str(), std::ios::out | std::ios::binary);
	if (!archivo.is_open()) return;

	for (size_t i = 0; i < lista.size(); i++) {
		archivo.write((const char*)&lista[i], sizeof(RegistroRanking));
	}
	archivo.close();
}
