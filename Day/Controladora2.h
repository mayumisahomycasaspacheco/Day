#pragma once
#include "Ruben.h"
#include "Carta.h"

using namespace System;
using namespace System::Drawing;

ref class Controladora2
{
private:
	Ruben^ ruben;
	Carta^ carta;
	Bitmap^ sprite_ruben;
	Bitmap^ sprite_carta;
	Bitmap^ sprite_corazon;
	System::Drawing::Font^ fuente_papel;
	System::Drawing::Font^ fuente_aviso;
	String^ texto_final;

	int ancho_ventana, alto_ventana;
	int fase;
	int contador;
	bool carta_activa;

public:
	Controladora2(int ancho_ventana, int alto_ventana);
	~Controladora2();

	void dibujar(Graphics^ graphics);
	void dibujar_papel(Graphics^ graphics);
	void mover();
	bool termino();
};

Controladora2::Controladora2(int ancho_ventana, int alto_ventana)
{
	this->ancho_ventana = ancho_ventana;
	this->alto_ventana = alto_ventana;

	sprite_ruben = gcnew Bitmap("sprites/Sprite-0005.png");
	sprite_carta = gcnew Bitmap("sprites/Sprite-0006.png");
	sprite_corazon = gcnew Bitmap("sprites/Sprite-0002.png");

	int x_ruben = ancho_ventana / 2 - (sprite_ruben->Width / 3 * 4) / 2;
	int y_ruben = alto_ventana * 6 / 10;

	ruben = gcnew Ruben(x_ruben, y_ruben, sprite_ruben);
	ruben->cambiar_estado(1);

	carta = gcnew Carta(ancho_ventana / 2 - (sprite_carta->Width / 2 * 3) / 2, -60, y_ruben, sprite_carta);

	fuente_papel = gcnew System::Drawing::Font("Segoe Script", 30, FontStyle::Bold);
	fuente_aviso = gcnew System::Drawing::Font("Consolas", 14, FontStyle::Bold);
	texto_final = "Te amo tres millones";

	fase = 0;
	contador = 0;
	carta_activa = true;
}

Controladora2::~Controladora2()
{
	delete sprite_ruben;
	delete sprite_carta;
	delete sprite_corazon;
	delete fuente_papel;
	delete fuente_aviso;
}