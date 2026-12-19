#pragma once
#include "Mayumi.h"
#include "Corazon.h"
#include "Buzon.h"

using namespace System;
using namespace System::Drawing;
using namespace System::Collections::Generic;

ref class Controladora
{
private:
	Mayumi^ mayumi;
	Buzon^ buzon;
	List<Corazon^>^ corazones;
	Bitmap^ sprite_mayumi;
	Bitmap^ sprite_corazon;
	Bitmap^ sprite_buzon;
	Random^ azar;
	System::Drawing::Font^ fuente;

	int ancho_ventana, alto_ventana;
	int total_corazones;
	int llevando;
	int entregados;
	int tiempo;
public:
	Controladora(int ancho_ventana, int alto_ventana);
	~Controladora();

	void crear_corazones();
	void dibujar(Graphics^ graphics);
	void dibujar_interfaz(Graphics^ graphics);
	void mover();
	Direccion direccion_mayumi();
	void cambiar_direccion_mayumi(Direccion direccion);
	void recoger_corazones();
	void entregar_corazones();
	void bajar_tiempo();
	bool gano();
	bool perdio();
};

Controladora::Controladora(int ancho_ventana, int alto_ventana)
{
	this->ancho_ventana = ancho_ventana;
	this->alto_ventana = alto_ventana;

	sprite_mayumi = gcnew Bitmap("sprites/Sprite-0001.png");
	sprite_corazon = gcnew Bitmap("sprites/Sprite-0002.png");
	sprite_buzon = gcnew Bitmap("sprites/Sprite-0003.png");
	
	mayumi = gcnew Mayumi(ancho_ventana, alto_ventana, sprite_mayumi);
	buzon = gcnew Buzon(ancho_ventana - 140, alto_ventana / 2 - 30, sprite_buzon);
	corazones = gcnew List<Corazon^>();
	azar = gcnew Random();
	fuente = gcnew System::Drawing::Font("Consolas", 16, FontStyle::Bold);
	
	total_corazones = 10;
	llevando = 0;
	entregados = 0;
	tiempo = 45;

	crear_corazones();
}

Controladora::~Controladora()
{
	delete sprite_mayumi;
	delete sprite_corazon;
	delete sprite_buzon;
	delete fuente;
}

void Controladora::crear_corazones()
{
	Rectangle zona_inicio = Rectangle(0, alto_ventana / 2 - 100, 180, 200);

	for (int i = 0; i < total_corazones; i++)
	{
		bool valido = false;
		Rectangle area;
		int x = 0;
		int y = 0;

		while (!valido)
		{
			x = azar->Next(20, ancho_ventana - sprite_corazon->Width / 2 * 3 - 20);
			y = azar->Next(90, alto_ventana - sprite_corazon->Height * 3 - 20);
			area = Rectangle(x, y, sprite_corazon->Width / 2 * 3, sprite_corazon->Height * 3);

			valido = true;

			if (area.IntersectsWith(buzon->area_entrega()) || area.IntersectsWith(zona_inicio))
			{
				valido = false;
			}

			for (int j = 0; j < corazones->Count && valido; j++)
			{
				Rectangle otro = corazones[j]->area_colision();
				otro.Inflate(50, 50);

				if (area.IntersectsWith(otro))
				{
					valido = false;
				}
			}
		}

		corazones->Add(gcnew Corazon(x, y, sprite_corazon));
	}
}

void Controladora::dibujar(Graphics^ graphics)
{
	graphics->InterpolationMode = System::Drawing::Drawing2D::InterpolationMode::NearestNeighbor;
	graphics->PixelOffsetMode = System::Drawing::Drawing2D::PixelOffsetMode::Half;

	buzon->dibujar_sprite_buzon(graphics);

	for (int i = 0; i < corazones->Count; i++)
	{
		corazones[i]->dibujar_sprite_corazon(graphics);
	}

	mayumi->dibujar(graphics);

	dibujar_interfaz(graphics);
}

void Controladora::dibujar_interfaz(Graphics^ graphics)
{
	SolidBrush^ panel = gcnew SolidBrush(Color::FromArgb(150, 10, 12, 30));
	SolidBrush^ sombra = gcnew SolidBrush(Color::Black);
	SolidBrush^ texto = gcnew SolidBrush(Color::White);
	Color color_tiempo = Color::White;

	if (tiempo <= 10)
	{
		color_tiempo = Color::FromArgb(255, 110, 120);
	}

	SolidBrush^ texto_tiempo = gcnew SolidBrush(color_tiempo);

	graphics->FillRectangle(panel, 10, 10, 300, 70);

	graphics->DrawString(String::Format("Tiempo: {0}", tiempo), fuente, sombra, 22.0f, 17.0f);
	graphics->DrawString(String::Format("Tiempo: {0}", tiempo), fuente, texto_tiempo, 20.0f, 15.0f);

	graphics->DrawString(String::Format("Corazones: {0}/{1}", entregados, total_corazones), fuente, sombra, 22.0f, 47.0f);
	graphics->DrawString(String::Format("Corazones: {0}/{1}", entregados, total_corazones), fuente, texto, 20.0f, 45.0f);

	if (llevando > 0)
	{
		graphics->DrawString(String::Format("Llevas {0}: Ve al buzon", llevando), fuente, sombra, 22.0f, 87.0f);
		graphics->DrawString(String::Format("LLevas {0}: Ve al buzon", llevando), fuente, texto, 20.0f, 85.0f);
	}

	delete panel;
	delete sombra;
	delete texto;
	delete texto_tiempo;
}

void Controladora::cambiar_direccion_mayumi(Direccion direccion)
{
	mayumi->cambiar_direccion(direccion);
}

Direccion Controladora::direccion_mayumi()
{
	return mayumi->direccion_actual();
}

void Controladora::mover()
{
	mayumi->mover(ancho_ventana, alto_ventana);

	for (int i = 0; i < corazones->Count; i++)
	{
		corazones[i]->animar();
	}
}

void Controladora::recoger_corazones()
{
	for (int i = corazones->Count - 1; i >= 0; i--)
	{
		if (mayumi->area_captura().IntersectsWith(corazones[i]->area_colision()))
		{
			llevando = llevando + 1;
			corazones->RemoveAt(i);
		}
	}
}

void Controladora::entregar_corazones()
{
	if (llevando > 0 && mayumi->area_captura().IntersectsWith(buzon->area_entrega()))
	{
		entregados = entregados + llevando;
		llevando = 0;
	}
}

void Controladora::bajar_tiempo()
{
	if (tiempo > 0)
	{
		tiempo = tiempo - 1;
	}
}

bool Controladora::gano()
{
	return entregados >= total_corazones;
}

bool Controladora::perdio()
{
	return tiempo <= 0 && !gano();
}