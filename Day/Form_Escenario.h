#pragma once
#include "Controladora.h"
#include "Form_Final.h"

namespace Day {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	/// <summary>
	/// Resumen de Form_Escenario
	/// </summary>
	public ref class Form_Escenario : public System::Windows::Forms::Form
	{
	public:
		Form_Escenario(void)
		{
			InitializeComponent();
			//
			//TODO: agregar código de constructor aquí
			//

			this->DoubleBuffered = true;
			juego = gcnew Controladora(this->ClientSize.Width, this->ClientSize.Height);
		}

	protected:
		/// <summary>
		/// Limpiar los recursos que se estén usando.
		/// </summary>
		~Form_Escenario()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::ComponentModel::IContainer^ components;
	protected:
	private: System::Windows::Forms::Timer^ timer1;
	private: System::Windows::Forms::Timer^ timer2;

	private:
		/// <summary>
		/// Variable del diseñador necesaria.
		/// </summary>

		Controladora^ juego;

#pragma region Windows Form Designer generated code
		/// <summary>
		/// Método necesario para admitir el Diseñador. No se puede modificar
		/// el contenido de este método con el editor de código.
		/// </summary>
		void InitializeComponent(void)
		{
			this->components = (gcnew System::ComponentModel::Container());
			System::ComponentModel::ComponentResourceManager^ resources = (gcnew System::ComponentModel::ComponentResourceManager(Form_Escenario::typeid));
			this->timer1 = (gcnew System::Windows::Forms::Timer(this->components));
			this->timer2 = (gcnew System::Windows::Forms::Timer(this->components));
			this->SuspendLayout();
			// 
			// timer1
			// 
			this->timer1->Enabled = true;
			this->timer1->Interval = 30;
			this->timer1->Tick += gcnew System::EventHandler(this, &Form_Escenario::timer1_Tick);
			// 
			// timer2
			// 
			this->timer2->Enabled = true;
			this->timer2->Interval = 1000;
			this->timer2->Tick += gcnew System::EventHandler(this, &Form_Escenario::timer2_Tick);
			// 
			// Form_Escenario
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(8, 16);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->BackgroundImage = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"$this.BackgroundImage")));
			this->BackgroundImageLayout = System::Windows::Forms::ImageLayout::Stretch;
			this->ClientSize = System::Drawing::Size(992, 664);
			this->DoubleBuffered = true;
			this->Name = L"Form_Escenario";
			this->Text = L"Form_Escenario";
			this->Paint += gcnew System::Windows::Forms::PaintEventHandler(this, &Form_Escenario::Form_Escenario_Paint);
			this->KeyDown += gcnew System::Windows::Forms::KeyEventHandler(this, &Form_Escenario::Form_Escenario_KeyDown);
			this->KeyUp += gcnew System::Windows::Forms::KeyEventHandler(this, &Form_Escenario::Form_Escenario_KeyUp);
			this->ResumeLayout(false);

		}
#pragma endregion
	private: System::Void timer1_Tick(System::Object^ sender, System::EventArgs^ e) 
	{
		juego->mover();
		juego->recoger_corazones();
		juego->entregar_corazones();

		if (juego->gano())
		{
			timer1->Stop();
			this->Invalidate();
			this->Update();

			timer2->Stop();

			Form_Final^ form_final = gcnew Form_Final();
			form_final->ShowDialog();

			this->Close();
			return;
		}

		this->Invalidate();
	}
	private: System::Void Form_Escenario_KeyDown(System::Object^ sender, System::Windows::Forms::KeyEventArgs^ e) 
	{
		if (e->KeyCode == Keys::Left || e->KeyCode == Keys::A)
		{
			juego->cambiar_direccion_mayumi(Direccion::Izquierda);
		}

		if (e->KeyCode == Keys::Right || e->KeyCode == Keys::D)
		{
			juego->cambiar_direccion_mayumi(Direccion::Derecha);
		}

		if (e->KeyCode == Keys::Up || e->KeyCode == Keys::W)
		{
			juego->cambiar_direccion_mayumi(Direccion::Arriba);
		}

		if (e->KeyCode == Keys::Down || e->KeyCode == Keys::S)
		{
			juego->cambiar_direccion_mayumi(Direccion::Abajo);
		}
	}
	private: System::Void Form_Escenario_KeyUp(System::Object^ sender, System::Windows::Forms::KeyEventArgs^ e) 
	{
		if ((e->KeyCode == Keys::Left || e->KeyCode == Keys::A) && juego->direccion_mayumi() == Direccion::Izquierda)
		{
			juego->cambiar_direccion_mayumi(Direccion::Ninguna);
		}

		if ((e->KeyCode == Keys::Right || e->KeyCode == Keys::D) && juego->direccion_mayumi() == Direccion::Derecha)
		{
			juego->cambiar_direccion_mayumi(Direccion::Ninguna);
		}

		if ((e->KeyCode == Keys::Up || e->KeyCode == Keys::W) && juego->direccion_mayumi() == Direccion::Arriba)
		{
			juego->cambiar_direccion_mayumi(Direccion::Ninguna);
		}

		if ((e->KeyCode == Keys::Down || e->KeyCode == Keys::S) && juego->direccion_mayumi() == Direccion::Abajo)
		{
			juego->cambiar_direccion_mayumi(Direccion::Ninguna);
		}
	}
	private: System::Void Form_Escenario_Paint(System::Object^ sender, System::Windows::Forms::PaintEventArgs^ e) 
	{
		juego->dibujar(e->Graphics);
	}
private: System::Void timer2_Tick(System::Object^ sender, System::EventArgs^ e) 
{
	juego->bajar_tiempo();

	if (juego->perdio())
	{
		timer1->Stop();
		timer2->Stop();
		this->Invalidate();
		this->Update();
		MessageBox::Show("Time has run out... the letter didn't arrive.");
		this->Close();
	}
}
};
}
