#pragma once
#include "Controladora2.h"

namespace Day {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	/// <summary>
	/// Resumen de Form_Final
	/// </summary>
	public ref class Form_Final : public System::Windows::Forms::Form
	{
	public:
		Form_Final(void)
		{
			InitializeComponent();
			//
			//TODO: agregar código de constructor aquí
			//

			this->DoubleBuffered = true;
			juego = gcnew Controladora2(this->ClientSize.Width, this->ClientSize.Height);
		}

	protected:
		/// <summary>
		/// Limpiar los recursos que se estén usando.
		/// </summary>
		~Form_Final()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::ComponentModel::IContainer^ components;
	protected:
	private: System::Windows::Forms::Timer^ timer1;

	private:
		/// <summary>
		/// Variable del diseñador necesaria.
		/// </summary>

		Controladora2^ juego;

#pragma region Windows Form Designer generated code
		/// <summary>
		/// Método necesario para admitir el Diseñador. No se puede modificar
		/// el contenido de este método con el editor de código.
		/// </summary>
		void InitializeComponent(void)
		{
			this->components = (gcnew System::ComponentModel::Container());
			System::ComponentModel::ComponentResourceManager^ resources = (gcnew System::ComponentModel::ComponentResourceManager(Form_Final::typeid));
			this->timer1 = (gcnew System::Windows::Forms::Timer(this->components));
			this->SuspendLayout();
			// 
			// timer1
			// 
			this->timer1->Enabled = true;
			this->timer1->Interval = 30;
			this->timer1->Tick += gcnew System::EventHandler(this, &Form_Final::timer1_Tick);
			// 
			// Form_Final
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(8, 16);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->BackgroundImage = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"$this.BackgroundImage")));
			this->BackgroundImageLayout = System::Windows::Forms::ImageLayout::Stretch;
			this->ClientSize = System::Drawing::Size(992, 664);
			this->DoubleBuffered = true;
			this->Name = L"Form_Final";
			this->Text = L"Form_Final";
			this->Paint += gcnew System::Windows::Forms::PaintEventHandler(this, &Form_Final::Form_Final_Paint);
			this->KeyDown += gcnew System::Windows::Forms::KeyEventHandler(this, &Form_Final::Form_Final_KeyDown);
			this->ResumeLayout(false);

		}
#pragma endregion
	private: System::Void timer1_Tick(System::Object^ sender, System::EventArgs^ e) 
	{
		juego->mover();
		this->Invalidate();
	}
	private: System::Void Form_Final_KeyDown(System::Object^ sender, System::Windows::Forms::KeyEventArgs^ e) 
	{
		if (juego->termino() && (e->KeyCode == Keys::Enter || e->KeyCode == Keys::Space || e->KeyCode == Keys::Escape))
		{
			timer1->Stop();
			this->Close();
		}
	}
	private: System::Void Form_Final_Paint(System::Object^ sender, System::Windows::Forms::PaintEventArgs^ e) 
	{
		juego->dibujar(e->Graphics);
	}
	};
}
