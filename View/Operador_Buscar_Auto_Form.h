#pragma once

namespace View {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;
	using namespace System::Threading;
	using namespace controllerPrincipal;
	using namespace modelPrincipal;
	using namespace System::Collections::Generic;
	/// <summary>
	/// Summary for Operador_Buscar_Auto_Form
	/// </summary>
	public ref class Operador_Buscar_Auto_Form : public System::Windows::Forms::Form
	{
	public:
		Thread^ hiloActualizarGrid;
		delegate void delegadoGrid();

	private:
		Form^ FormularioForm;
		Operador^ operador_informacion;

		controller^ controlador_GUI;
		ControlEspacios^ controladorEspacios;
		TicketAuto^ ticket_temporal;


		ControlReporteFinanciero^ controladorFinansas;

		// Estados para guardar el ticket al registro
		//bool est_descartarTicket;
		bool est_pagoCompletado;
		bool est_bajarPlataformaCompletado;
		bool est_pagoAnulado;

		String^ nombreOperaro;
		int idOperario;

	private: System::Windows::Forms::Label^ label20;
	private: System::Windows::Forms::Label^ label21;
	private: System::Windows::Forms::TextBox^ tb_Nombre_Operario;
	private: System::Windows::Forms::DataGridViewTextBoxColumn^ Column_ID_Ticket;
	private: System::Windows::Forms::DataGridViewTextBoxColumn^ Colum_Codigo_B;
	private: System::Windows::Forms::DataGridViewTextBoxColumn^ Colum_Espacio_ID;
	private: System::Windows::Forms::DataGridViewTextBoxColumn^ Colum_Placa;
	private: System::Windows::Forms::DataGridViewTextBoxColumn^ Colum_Modelo;
	private: System::Windows::Forms::DataGridViewTextBoxColumn^ Colum_DNI;
	private: System::Windows::Forms::DataGridViewTextBoxColumn^ Colum_Peso;
	private: System::Windows::Forms::DataGridViewTextBoxColumn^ Colum_Precio_Base;
	private: System::Windows::Forms::NumericUpDown^ numeric_ID_Operario;

	public:
		Operador_Buscar_Auto_Form(Form^ entrada_FormularioForm,controller^ controler_GUI_entrada, ControlEspacios^ controladorEspacios_entrada, Operador^ ope_entrada)
		{

			operador_informacion = ope_entrada;

			InitializeComponent();

			if (this->operador_informacion != nullptr) {
				this->tb_Nombre_Operario->Text = operador_informacion->Nombre;
				this->tb_Nombre_Operario->Enabled = false;

				this->numeric_ID_Operario->Value = Convert::ToDecimal(operador_informacion->Id);
				this->numeric_ID_Operario->Enabled = false;


				nombreOperaro= operador_informacion->Nombre;
				idOperario= operador_informacion->Id;
			}

			//
			//TODO: Add the constructor code here

			FormularioForm = entrada_FormularioForm;
			controlador_GUI = controler_GUI_entrada;
			controladorEspacios = controladorEspacios_entrada;

			ticket_temporal = nullptr;

			// Estados para guardar el ticket al registro
			//est_descartarTicket = false;

			est_pagoCompletado = false;
			est_bajarPlataformaCompletado = false;
			est_pagoAnulado = false;

			// Generamos un controlador para ver si guardaremos o no o algo asi xd
			controladorFinansas = gcnew ControlReporteFinanciero();

			hiloActualizarGrid = gcnew Thread(gcnew ThreadStart(this, &Operador_Buscar_Auto_Form::ActualizarGrid));
			hiloActualizarGrid->Start();
		}

		void ActualizarGrid() {
			while (true) {
				try {
					if (!this->IsDisposed && !this->Disposing && this->IsHandleCreated) {
						Thread::Sleep(3000);
						delegadoGrid^ grid = gcnew delegadoGrid(this, &Operador_Buscar_Auto_Form::actualizar_grilla);
						this->Invoke(grid);
					}
				}
				catch (Exception^ e) {
					// Manejar la excepción aquí
					Console::WriteLine("Excepción capturada en ActualizarGrid: " + e->Message);
				}
			}
		}
	protected:
		/// <summary>
		/// Clean up any resources being used.
		/// </summary>
		~Operador_Buscar_Auto_Form()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::Label^ label1;
	private: System::Windows::Forms::Label^ label2;
	private: System::Windows::Forms::ComboBox^ cb_Buscar_Por;

	private: System::Windows::Forms::Label^ label3;
	private: System::Windows::Forms::TextBox^ tb_Dato_Busqueda;

	private: System::Windows::Forms::DataGridView^ dataGridView1;
	private: System::Windows::Forms::Button^ btn_Buscar_Registro;
	private: System::Windows::Forms::Label^ label4;
	private: System::Windows::Forms::Label^ label5;
	private: System::Windows::Forms::Label^ label6;
	private: System::Windows::Forms::Label^ label7;
	private: System::Windows::Forms::Label^ label8;
	private: System::Windows::Forms::TextBox^ tb_ID_Espacio;
	private: System::Windows::Forms::TextBox^ tb_Placa_Vehiculo;
	private: System::Windows::Forms::TextBox^ tb_Modelo_Vehiculo;
	private: System::Windows::Forms::Label^ label9;
	private: System::Windows::Forms::Label^ label10;
	private: System::Windows::Forms::TextBox^ tb_DNI;
	private: System::Windows::Forms::Label^ label11;
	private: System::Windows::Forms::Button^ btn_Obtener_Precio_por_Estacionar;


	private: System::Windows::Forms::Button^ btn_Bajar_Espacio;



	private: System::Windows::Forms::Button^ btn_Imprimir_Boleta;

	private: System::Windows::Forms::Label^ label12;
	private: System::Windows::Forms::TextBox^ tb_Fecha_Entrada;

	private: System::Windows::Forms::Label^ label13;
	private: System::Windows::Forms::Label^ label14;
	private: System::Windows::Forms::TextBox^ tb_Hora_Ingreso;

	private: System::Windows::Forms::Label^ label15;


	private: System::Windows::Forms::Label^ label16;
	private: System::Windows::Forms::TextBox^ tb_Fecha_Salida;

	private: System::Windows::Forms::Label^ label17;
	private: System::Windows::Forms::TextBox^ tb_Hora_Salida;

	private: System::Windows::Forms::Label^ label18;
	private: System::Windows::Forms::TextBox^ tb_Tiempo_Transcurrido;

	private: System::Windows::Forms::Label^ label19;
	private: System::Windows::Forms::NumericUpDown^ numeric_Precio_Base;

	private: System::Windows::Forms::NumericUpDown^ numeric_Peso_Vehiculo;
	private: System::Windows::Forms::Button^ btn_Regresar_Formulario;
	private: System::Windows::Forms::Button^ btn_Procesar_Pago;













	private: System::Windows::Forms::Button^ btn_Anular_Pago;
	private: System::Windows::Forms::NumericUpDown^ numeric_Precio_por_Estacionar;









	private: System::Windows::Forms::PictureBox^ pictureBox1;










	protected:

	private:
		/// <summary>
		/// Required designer variable.
		/// </summary>
		System::ComponentModel::Container ^components;

#pragma region Windows Form Designer generated code
		/// <summary>
		/// Required method for Designer support - do not modify
		/// the contents of this method with the code editor.
		/// </summary>
		void InitializeComponent(void)
		{
			this->label1 = (gcnew System::Windows::Forms::Label());
			this->label2 = (gcnew System::Windows::Forms::Label());
			this->cb_Buscar_Por = (gcnew System::Windows::Forms::ComboBox());
			this->label3 = (gcnew System::Windows::Forms::Label());
			this->tb_Dato_Busqueda = (gcnew System::Windows::Forms::TextBox());
			this->dataGridView1 = (gcnew System::Windows::Forms::DataGridView());
			this->Column_ID_Ticket = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->Colum_Codigo_B = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->Colum_Espacio_ID = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->Colum_Placa = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->Colum_Modelo = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->Colum_DNI = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->Colum_Peso = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->Colum_Precio_Base = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->btn_Buscar_Registro = (gcnew System::Windows::Forms::Button());
			this->label4 = (gcnew System::Windows::Forms::Label());
			this->label5 = (gcnew System::Windows::Forms::Label());
			this->label6 = (gcnew System::Windows::Forms::Label());
			this->label7 = (gcnew System::Windows::Forms::Label());
			this->label8 = (gcnew System::Windows::Forms::Label());
			this->tb_ID_Espacio = (gcnew System::Windows::Forms::TextBox());
			this->tb_Placa_Vehiculo = (gcnew System::Windows::Forms::TextBox());
			this->tb_Modelo_Vehiculo = (gcnew System::Windows::Forms::TextBox());
			this->label9 = (gcnew System::Windows::Forms::Label());
			this->label10 = (gcnew System::Windows::Forms::Label());
			this->tb_DNI = (gcnew System::Windows::Forms::TextBox());
			this->label11 = (gcnew System::Windows::Forms::Label());
			this->btn_Obtener_Precio_por_Estacionar = (gcnew System::Windows::Forms::Button());
			this->btn_Bajar_Espacio = (gcnew System::Windows::Forms::Button());
			this->btn_Imprimir_Boleta = (gcnew System::Windows::Forms::Button());
			this->label12 = (gcnew System::Windows::Forms::Label());
			this->tb_Fecha_Entrada = (gcnew System::Windows::Forms::TextBox());
			this->label13 = (gcnew System::Windows::Forms::Label());
			this->label14 = (gcnew System::Windows::Forms::Label());
			this->tb_Hora_Ingreso = (gcnew System::Windows::Forms::TextBox());
			this->label15 = (gcnew System::Windows::Forms::Label());
			this->label16 = (gcnew System::Windows::Forms::Label());
			this->tb_Fecha_Salida = (gcnew System::Windows::Forms::TextBox());
			this->label17 = (gcnew System::Windows::Forms::Label());
			this->tb_Hora_Salida = (gcnew System::Windows::Forms::TextBox());
			this->label18 = (gcnew System::Windows::Forms::Label());
			this->tb_Tiempo_Transcurrido = (gcnew System::Windows::Forms::TextBox());
			this->label19 = (gcnew System::Windows::Forms::Label());
			this->numeric_Precio_Base = (gcnew System::Windows::Forms::NumericUpDown());
			this->numeric_Peso_Vehiculo = (gcnew System::Windows::Forms::NumericUpDown());
			this->btn_Regresar_Formulario = (gcnew System::Windows::Forms::Button());
			this->btn_Procesar_Pago = (gcnew System::Windows::Forms::Button());
			this->btn_Anular_Pago = (gcnew System::Windows::Forms::Button());
			this->numeric_Precio_por_Estacionar = (gcnew System::Windows::Forms::NumericUpDown());
			this->pictureBox1 = (gcnew System::Windows::Forms::PictureBox());
			this->label20 = (gcnew System::Windows::Forms::Label());
			this->label21 = (gcnew System::Windows::Forms::Label());
			this->tb_Nombre_Operario = (gcnew System::Windows::Forms::TextBox());
			this->numeric_ID_Operario = (gcnew System::Windows::Forms::NumericUpDown());
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView1))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->numeric_Precio_Base))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->numeric_Peso_Vehiculo))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->numeric_Precio_por_Estacionar))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pictureBox1))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->numeric_ID_Operario))->BeginInit();
			this->SuspendLayout();
			// 
			// label1
			// 
			this->label1->AutoSize = true;
			this->label1->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 11, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->label1->Location = System::Drawing::Point(26, 19);
			this->label1->Margin = System::Windows::Forms::Padding(2, 0, 2, 0);
			this->label1->Name = L"label1";
			this->label1->Size = System::Drawing::Size(166, 18);
			this->label1->TabIndex = 0;
			this->label1->Text = L"Buscar Auto para Salida";
			// 
			// label2
			// 
			this->label2->AutoSize = true;
			this->label2->Location = System::Drawing::Point(27, 76);
			this->label2->Margin = System::Windows::Forms::Padding(2, 0, 2, 0);
			this->label2->Name = L"label2";
			this->label2->Size = System::Drawing::Size(61, 13);
			this->label2->TabIndex = 1;
			this->label2->Text = L"Buscar por ";
			// 
			// cb_Buscar_Por
			// 
			this->cb_Buscar_Por->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cb_Buscar_Por->FormattingEnabled = true;
			this->cb_Buscar_Por->Items->AddRange(gcnew cli::array< System::Object^  >(4) { L"Codigo Barras", L"Placa", L"DNI", L"ID Ticket" });
			this->cb_Buscar_Por->Location = System::Drawing::Point(88, 74);
			this->cb_Buscar_Por->Margin = System::Windows::Forms::Padding(2, 2, 2, 2);
			this->cb_Buscar_Por->Name = L"cb_Buscar_Por";
			this->cb_Buscar_Por->Size = System::Drawing::Size(114, 21);
			this->cb_Buscar_Por->TabIndex = 2;
			// 
			// label3
			// 
			this->label3->AutoSize = true;
			this->label3->Location = System::Drawing::Point(26, 112);
			this->label3->Margin = System::Windows::Forms::Padding(2, 0, 2, 0);
			this->label3->Name = L"label3";
			this->label3->Size = System::Drawing::Size(134, 13);
			this->label3->TabIndex = 3;
			this->label3->Text = L"Ingresar dato de busqueda";
			// 
			// tb_Dato_Busqueda
			// 
			this->tb_Dato_Busqueda->Location = System::Drawing::Point(29, 128);
			this->tb_Dato_Busqueda->Margin = System::Windows::Forms::Padding(2, 2, 2, 2);
			this->tb_Dato_Busqueda->Name = L"tb_Dato_Busqueda";
			this->tb_Dato_Busqueda->Size = System::Drawing::Size(89, 20);
			this->tb_Dato_Busqueda->TabIndex = 4;
			// 
			// dataGridView1
			// 
			this->dataGridView1->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dataGridView1->Columns->AddRange(gcnew cli::array< System::Windows::Forms::DataGridViewColumn^  >(8) {
				this->Column_ID_Ticket,
					this->Colum_Codigo_B, this->Colum_Espacio_ID, this->Colum_Placa, this->Colum_Modelo, this->Colum_DNI, this->Colum_Peso, this->Colum_Precio_Base
			});
			this->dataGridView1->Location = System::Drawing::Point(232, 76);
			this->dataGridView1->Margin = System::Windows::Forms::Padding(2, 2, 2, 2);
			this->dataGridView1->Name = L"dataGridView1";
			this->dataGridView1->RowHeadersWidth = 51;
			this->dataGridView1->RowTemplate->Height = 24;
			this->dataGridView1->Size = System::Drawing::Size(805, 133);
			this->dataGridView1->TabIndex = 5;
			// 
			// Column_ID_Ticket
			// 
			this->Column_ID_Ticket->HeaderText = L"ID Ticket";
			this->Column_ID_Ticket->MinimumWidth = 6;
			this->Column_ID_Ticket->Name = L"Column_ID_Ticket";
			this->Column_ID_Ticket->Width = 50;
			// 
			// Colum_Codigo_B
			// 
			this->Colum_Codigo_B->HeaderText = L"Codigo B";
			this->Colum_Codigo_B->MinimumWidth = 6;
			this->Colum_Codigo_B->Name = L"Colum_Codigo_B";
			this->Colum_Codigo_B->Width = 125;
			// 
			// Colum_Espacio_ID
			// 
			this->Colum_Espacio_ID->HeaderText = L"Espacio";
			this->Colum_Espacio_ID->MinimumWidth = 6;
			this->Colum_Espacio_ID->Name = L"Colum_Espacio_ID";
			this->Colum_Espacio_ID->Width = 125;
			// 
			// Colum_Placa
			// 
			this->Colum_Placa->HeaderText = L"Placa";
			this->Colum_Placa->MinimumWidth = 6;
			this->Colum_Placa->Name = L"Colum_Placa";
			this->Colum_Placa->Width = 75;
			// 
			// Colum_Modelo
			// 
			this->Colum_Modelo->HeaderText = L"Modelo";
			this->Colum_Modelo->MinimumWidth = 6;
			this->Colum_Modelo->Name = L"Colum_Modelo";
			this->Colum_Modelo->Width = 125;
			// 
			// Colum_DNI
			// 
			this->Colum_DNI->HeaderText = L"DNI";
			this->Colum_DNI->MinimumWidth = 6;
			this->Colum_DNI->Name = L"Colum_DNI";
			this->Colum_DNI->Width = 125;
			// 
			// Colum_Peso
			// 
			this->Colum_Peso->HeaderText = L"Peso";
			this->Colum_Peso->MinimumWidth = 6;
			this->Colum_Peso->Name = L"Colum_Peso";
			this->Colum_Peso->Width = 50;
			// 
			// Colum_Precio_Base
			// 
			this->Colum_Precio_Base->HeaderText = L"Precio Base";
			this->Colum_Precio_Base->MinimumWidth = 6;
			this->Colum_Precio_Base->Name = L"Colum_Precio_Base";
			this->Colum_Precio_Base->Width = 125;
			// 
			// btn_Buscar_Registro
			// 
			this->btn_Buscar_Registro->Location = System::Drawing::Point(28, 162);
			this->btn_Buscar_Registro->Margin = System::Windows::Forms::Padding(2, 2, 2, 2);
			this->btn_Buscar_Registro->Name = L"btn_Buscar_Registro";
			this->btn_Buscar_Registro->Size = System::Drawing::Size(179, 33);
			this->btn_Buscar_Registro->TabIndex = 6;
			this->btn_Buscar_Registro->Text = L"Buscar Registro";
			this->btn_Buscar_Registro->UseVisualStyleBackColor = true;
			this->btn_Buscar_Registro->Click += gcnew System::EventHandler(this, &Operador_Buscar_Auto_Form::btn_Buscar_Registro_Click);
			// 
			// label4
			// 
			this->label4->AutoSize = true;
			this->label4->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 11, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->label4->Location = System::Drawing::Point(25, 230);
			this->label4->Margin = System::Windows::Forms::Padding(2, 0, 2, 0);
			this->label4->Name = L"label4";
			this->label4->Size = System::Drawing::Size(131, 18);
			this->label4->TabIndex = 7;
			this->label4->Text = L"Datos del Registro";
			// 
			// label5
			// 
			this->label5->AutoSize = true;
			this->label5->Location = System::Drawing::Point(26, 318);
			this->label5->Margin = System::Windows::Forms::Padding(2, 0, 2, 0);
			this->label5->Name = L"label5";
			this->label5->Size = System::Drawing::Size(59, 13);
			this->label5->TabIndex = 8;
			this->label5->Text = L"ID Espacio";
			// 
			// label6
			// 
			this->label6->AutoSize = true;
			this->label6->Location = System::Drawing::Point(26, 356);
			this->label6->Margin = System::Windows::Forms::Padding(2, 0, 2, 0);
			this->label6->Name = L"label6";
			this->label6->Size = System::Drawing::Size(78, 13);
			this->label6->TabIndex = 9;
			this->label6->Text = L"Placa Vehiculo";
			// 
			// label7
			// 
			this->label7->AutoSize = true;
			this->label7->Location = System::Drawing::Point(26, 396);
			this->label7->Margin = System::Windows::Forms::Padding(2, 0, 2, 0);
			this->label7->Name = L"label7";
			this->label7->Size = System::Drawing::Size(85, 13);
			this->label7->TabIndex = 10;
			this->label7->Text = L"Modelo vehiculo";
			// 
			// label8
			// 
			this->label8->AutoSize = true;
			this->label8->Location = System::Drawing::Point(26, 273);
			this->label8->Margin = System::Windows::Forms::Padding(2, 0, 2, 0);
			this->label8->Name = L"label8";
			this->label8->Size = System::Drawing::Size(79, 13);
			this->label8->TabIndex = 11;
			this->label8->Text = L"Datos Vehiculo";
			// 
			// tb_ID_Espacio
			// 
			this->tb_ID_Espacio->Location = System::Drawing::Point(126, 314);
			this->tb_ID_Espacio->Margin = System::Windows::Forms::Padding(2, 2, 2, 2);
			this->tb_ID_Espacio->Name = L"tb_ID_Espacio";
			this->tb_ID_Espacio->Size = System::Drawing::Size(110, 20);
			this->tb_ID_Espacio->TabIndex = 12;
			// 
			// tb_Placa_Vehiculo
			// 
			this->tb_Placa_Vehiculo->Location = System::Drawing::Point(127, 354);
			this->tb_Placa_Vehiculo->Margin = System::Windows::Forms::Padding(2, 2, 2, 2);
			this->tb_Placa_Vehiculo->Name = L"tb_Placa_Vehiculo";
			this->tb_Placa_Vehiculo->Size = System::Drawing::Size(108, 20);
			this->tb_Placa_Vehiculo->TabIndex = 13;
			// 
			// tb_Modelo_Vehiculo
			// 
			this->tb_Modelo_Vehiculo->Location = System::Drawing::Point(127, 392);
			this->tb_Modelo_Vehiculo->Margin = System::Windows::Forms::Padding(2, 2, 2, 2);
			this->tb_Modelo_Vehiculo->Name = L"tb_Modelo_Vehiculo";
			this->tb_Modelo_Vehiculo->Size = System::Drawing::Size(108, 20);
			this->tb_Modelo_Vehiculo->TabIndex = 14;
			// 
			// label9
			// 
			this->label9->AutoSize = true;
			this->label9->Location = System::Drawing::Point(304, 416);
			this->label9->Margin = System::Windows::Forms::Padding(2, 0, 2, 0);
			this->label9->Name = L"label9";
			this->label9->Size = System::Drawing::Size(88, 13);
			this->label9->TabIndex = 15;
			this->label9->Text = L"Datos Propietario";
			// 
			// label10
			// 
			this->label10->AutoSize = true;
			this->label10->Location = System::Drawing::Point(304, 392);
			this->label10->Margin = System::Windows::Forms::Padding(2, 0, 2, 0);
			this->label10->Name = L"label10";
			this->label10->Size = System::Drawing::Size(160, 13);
			this->label10->TabIndex = 16;
			this->label10->Text = L"Rellenar si no se completo antes";
			// 
			// tb_DNI
			// 
			this->tb_DNI->Location = System::Drawing::Point(350, 439);
			this->tb_DNI->Margin = System::Windows::Forms::Padding(2, 2, 2, 2);
			this->tb_DNI->Name = L"tb_DNI";
			this->tb_DNI->Size = System::Drawing::Size(87, 20);
			this->tb_DNI->TabIndex = 17;
			// 
			// label11
			// 
			this->label11->AutoSize = true;
			this->label11->Location = System::Drawing::Point(304, 444);
			this->label11->Margin = System::Windows::Forms::Padding(2, 0, 2, 0);
			this->label11->Name = L"label11";
			this->label11->Size = System::Drawing::Size(26, 13);
			this->label11->TabIndex = 18;
			this->label11->Text = L"DNI";
			// 
			// btn_Obtener_Precio_por_Estacionar
			// 
			this->btn_Obtener_Precio_por_Estacionar->Location = System::Drawing::Point(494, 348);
			this->btn_Obtener_Precio_por_Estacionar->Margin = System::Windows::Forms::Padding(2, 2, 2, 2);
			this->btn_Obtener_Precio_por_Estacionar->Name = L"btn_Obtener_Precio_por_Estacionar";
			this->btn_Obtener_Precio_por_Estacionar->Size = System::Drawing::Size(189, 38);
			this->btn_Obtener_Precio_por_Estacionar->TabIndex = 19;
			this->btn_Obtener_Precio_por_Estacionar->Text = L"Obtener Precio por Estacionar";
			this->btn_Obtener_Precio_por_Estacionar->UseVisualStyleBackColor = true;
			this->btn_Obtener_Precio_por_Estacionar->Click += gcnew System::EventHandler(this, &Operador_Buscar_Auto_Form::btn_Obtener_Precio_por_Estacionar_Click);
			// 
			// btn_Bajar_Espacio
			// 
			this->btn_Bajar_Espacio->Location = System::Drawing::Point(494, 431);
			this->btn_Bajar_Espacio->Margin = System::Windows::Forms::Padding(2, 2, 2, 2);
			this->btn_Bajar_Espacio->Name = L"btn_Bajar_Espacio";
			this->btn_Bajar_Espacio->Size = System::Drawing::Size(85, 47);
			this->btn_Bajar_Espacio->TabIndex = 21;
			this->btn_Bajar_Espacio->Text = L"Bajar Espacio";
			this->btn_Bajar_Espacio->UseVisualStyleBackColor = true;
			this->btn_Bajar_Espacio->Click += gcnew System::EventHandler(this, &Operador_Buscar_Auto_Form::btn_Bajar_Espacio_Click);
			// 
			// btn_Imprimir_Boleta
			// 
			this->btn_Imprimir_Boleta->Location = System::Drawing::Point(720, 348);
			this->btn_Imprimir_Boleta->Margin = System::Windows::Forms::Padding(2, 2, 2, 2);
			this->btn_Imprimir_Boleta->Name = L"btn_Imprimir_Boleta";
			this->btn_Imprimir_Boleta->Size = System::Drawing::Size(84, 75);
			this->btn_Imprimir_Boleta->TabIndex = 22;
			this->btn_Imprimir_Boleta->Text = L"Imprimir Boleta";
			this->btn_Imprimir_Boleta->UseVisualStyleBackColor = true;
			// 
			// label12
			// 
			this->label12->AutoSize = true;
			this->label12->Location = System::Drawing::Point(26, 526);
			this->label12->Margin = System::Windows::Forms::Padding(2, 0, 2, 0);
			this->label12->Name = L"label12";
			this->label12->Size = System::Drawing::Size(77, 13);
			this->label12->TabIndex = 23;
			this->label12->Text = L"Fecha Entrada";
			// 
			// tb_Fecha_Entrada
			// 
			this->tb_Fecha_Entrada->Location = System::Drawing::Point(128, 522);
			this->tb_Fecha_Entrada->Margin = System::Windows::Forms::Padding(2, 2, 2, 2);
			this->tb_Fecha_Entrada->Name = L"tb_Fecha_Entrada";
			this->tb_Fecha_Entrada->Size = System::Drawing::Size(81, 20);
			this->tb_Fecha_Entrada->TabIndex = 24;
			// 
			// label13
			// 
			this->label13->AutoSize = true;
			this->label13->Location = System::Drawing::Point(27, 495);
			this->label13->Margin = System::Windows::Forms::Padding(2, 0, 2, 0);
			this->label13->Name = L"label13";
			this->label13->Size = System::Drawing::Size(131, 13);
			this->label13->TabIndex = 25;
			this->label13->Text = L"Datos de Almacenamiento";
			// 
			// label14
			// 
			this->label14->AutoSize = true;
			this->label14->Location = System::Drawing::Point(268, 526);
			this->label14->Margin = System::Windows::Forms::Padding(2, 0, 2, 0);
			this->label14->Name = L"label14";
			this->label14->Size = System::Drawing::Size(68, 13);
			this->label14->TabIndex = 26;
			this->label14->Text = L"Hora Ingreso";
			// 
			// tb_Hora_Ingreso
			// 
			this->tb_Hora_Ingreso->Location = System::Drawing::Point(355, 522);
			this->tb_Hora_Ingreso->Margin = System::Windows::Forms::Padding(2, 2, 2, 2);
			this->tb_Hora_Ingreso->Name = L"tb_Hora_Ingreso";
			this->tb_Hora_Ingreso->Size = System::Drawing::Size(87, 20);
			this->tb_Hora_Ingreso->TabIndex = 27;
			// 
			// label15
			// 
			this->label15->AutoSize = true;
			this->label15->Location = System::Drawing::Point(27, 431);
			this->label15->Margin = System::Windows::Forms::Padding(2, 0, 2, 0);
			this->label15->Name = L"label15";
			this->label15->Size = System::Drawing::Size(75, 13);
			this->label15->TabIndex = 28;
			this->label15->Text = L"Peso Vehiculo";
			// 
			// label16
			// 
			this->label16->AutoSize = true;
			this->label16->Location = System::Drawing::Point(26, 555);
			this->label16->Margin = System::Windows::Forms::Padding(2, 0, 2, 0);
			this->label16->Name = L"label16";
			this->label16->Size = System::Drawing::Size(69, 13);
			this->label16->TabIndex = 30;
			this->label16->Text = L"Fecha Salida";
			// 
			// tb_Fecha_Salida
			// 
			this->tb_Fecha_Salida->Location = System::Drawing::Point(126, 552);
			this->tb_Fecha_Salida->Margin = System::Windows::Forms::Padding(2, 2, 2, 2);
			this->tb_Fecha_Salida->Name = L"tb_Fecha_Salida";
			this->tb_Fecha_Salida->Size = System::Drawing::Size(82, 20);
			this->tb_Fecha_Salida->TabIndex = 31;
			// 
			// label17
			// 
			this->label17->AutoSize = true;
			this->label17->Location = System::Drawing::Point(268, 557);
			this->label17->Margin = System::Windows::Forms::Padding(2, 0, 2, 0);
			this->label17->Name = L"label17";
			this->label17->Size = System::Drawing::Size(62, 13);
			this->label17->TabIndex = 32;
			this->label17->Text = L"Hora Salida";
			// 
			// tb_Hora_Salida
			// 
			this->tb_Hora_Salida->Location = System::Drawing::Point(355, 552);
			this->tb_Hora_Salida->Margin = System::Windows::Forms::Padding(2, 2, 2, 2);
			this->tb_Hora_Salida->Name = L"tb_Hora_Salida";
			this->tb_Hora_Salida->Size = System::Drawing::Size(87, 20);
			this->tb_Hora_Salida->TabIndex = 33;
			// 
			// label18
			// 
			this->label18->AutoSize = true;
			this->label18->Location = System::Drawing::Point(501, 533);
			this->label18->Margin = System::Windows::Forms::Padding(2, 0, 2, 0);
			this->label18->Name = L"label18";
			this->label18->Size = System::Drawing::Size(104, 13);
			this->label18->TabIndex = 34;
			this->label18->Text = L"Tiempo Transcurrido";
			// 
			// tb_Tiempo_Transcurrido
			// 
			this->tb_Tiempo_Transcurrido->Location = System::Drawing::Point(503, 552);
			this->tb_Tiempo_Transcurrido->Margin = System::Windows::Forms::Padding(2, 2, 2, 2);
			this->tb_Tiempo_Transcurrido->Name = L"tb_Tiempo_Transcurrido";
			this->tb_Tiempo_Transcurrido->Size = System::Drawing::Size(98, 20);
			this->tb_Tiempo_Transcurrido->TabIndex = 35;
			// 
			// label19
			// 
			this->label19->AutoSize = true;
			this->label19->Location = System::Drawing::Point(664, 533);
			this->label19->Margin = System::Windows::Forms::Padding(2, 0, 2, 0);
			this->label19->Name = L"label19";
			this->label19->Size = System::Drawing::Size(78, 13);
			this->label19->TabIndex = 36;
			this->label19->Text = L"PRECIO BASE";
			// 
			// numeric_Precio_Base
			// 
			this->numeric_Precio_Base->DecimalPlaces = 2;
			this->numeric_Precio_Base->Location = System::Drawing::Point(666, 552);
			this->numeric_Precio_Base->Margin = System::Windows::Forms::Padding(2, 2, 2, 2);
			this->numeric_Precio_Base->Maximum = System::Decimal(gcnew cli::array< System::Int32 >(4) { 999999, 0, 0, 0 });
			this->numeric_Precio_Base->Name = L"numeric_Precio_Base";
			this->numeric_Precio_Base->Size = System::Drawing::Size(128, 20);
			this->numeric_Precio_Base->TabIndex = 37;
			// 
			// numeric_Peso_Vehiculo
			// 
			this->numeric_Peso_Vehiculo->DecimalPlaces = 2;
			this->numeric_Peso_Vehiculo->Location = System::Drawing::Point(126, 427);
			this->numeric_Peso_Vehiculo->Margin = System::Windows::Forms::Padding(2, 2, 2, 2);
			this->numeric_Peso_Vehiculo->Maximum = System::Decimal(gcnew cli::array< System::Int32 >(4) { 999999, 0, 0, 0 });
			this->numeric_Peso_Vehiculo->Name = L"numeric_Peso_Vehiculo";
			this->numeric_Peso_Vehiculo->Size = System::Drawing::Size(109, 20);
			this->numeric_Peso_Vehiculo->TabIndex = 38;
			// 
			// btn_Regresar_Formulario
			// 
			this->btn_Regresar_Formulario->Location = System::Drawing::Point(720, 19);
			this->btn_Regresar_Formulario->Margin = System::Windows::Forms::Padding(2, 2, 2, 2);
			this->btn_Regresar_Formulario->Name = L"btn_Regresar_Formulario";
			this->btn_Regresar_Formulario->Size = System::Drawing::Size(164, 36);
			this->btn_Regresar_Formulario->TabIndex = 39;
			this->btn_Regresar_Formulario->Text = L"Regresar a Formulario";
			this->btn_Regresar_Formulario->UseVisualStyleBackColor = true;
			this->btn_Regresar_Formulario->Click += gcnew System::EventHandler(this, &Operador_Buscar_Auto_Form::btn_Regresar_Formulario_Click);
			// 
			// btn_Procesar_Pago
			// 
			this->btn_Procesar_Pago->Location = System::Drawing::Point(607, 429);
			this->btn_Procesar_Pago->Margin = System::Windows::Forms::Padding(2, 2, 2, 2);
			this->btn_Procesar_Pago->Name = L"btn_Procesar_Pago";
			this->btn_Procesar_Pago->Size = System::Drawing::Size(86, 47);
			this->btn_Procesar_Pago->TabIndex = 40;
			this->btn_Procesar_Pago->Text = L"Procesar Pago";
			this->btn_Procesar_Pago->UseVisualStyleBackColor = true;
			this->btn_Procesar_Pago->Click += gcnew System::EventHandler(this, &Operador_Buscar_Auto_Form::btn_Procesar_Pago_Click);
			// 
			// btn_Anular_Pago
			// 
			this->btn_Anular_Pago->Location = System::Drawing::Point(720, 427);
			this->btn_Anular_Pago->Margin = System::Windows::Forms::Padding(2, 2, 2, 2);
			this->btn_Anular_Pago->Name = L"btn_Anular_Pago";
			this->btn_Anular_Pago->Size = System::Drawing::Size(84, 50);
			this->btn_Anular_Pago->TabIndex = 41;
			this->btn_Anular_Pago->Text = L"Anular Pago";
			this->btn_Anular_Pago->UseVisualStyleBackColor = true;
			this->btn_Anular_Pago->Click += gcnew System::EventHandler(this, &Operador_Buscar_Auto_Form::btn_Anular_Pago_Click);
			// 
			// numeric_Precio_por_Estacionar
			// 
			this->numeric_Precio_por_Estacionar->DecimalPlaces = 2;
			this->numeric_Precio_por_Estacionar->Location = System::Drawing::Point(500, 402);
			this->numeric_Precio_por_Estacionar->Margin = System::Windows::Forms::Padding(2, 2, 2, 2);
			this->numeric_Precio_por_Estacionar->Maximum = System::Decimal(gcnew cli::array< System::Int32 >(4) { 999999, 0, 0, 0 });
			this->numeric_Precio_por_Estacionar->Name = L"numeric_Precio_por_Estacionar";
			this->numeric_Precio_por_Estacionar->Size = System::Drawing::Size(182, 20);
			this->numeric_Precio_por_Estacionar->TabIndex = 42;
			// 
			// pictureBox1
			// 
			this->pictureBox1->Location = System::Drawing::Point(824, 269);
			this->pictureBox1->Name = L"pictureBox1";
			this->pictureBox1->Size = System::Drawing::Size(213, 303);
			this->pictureBox1->TabIndex = 43;
			this->pictureBox1->TabStop = false;
			this->pictureBox1->Paint += gcnew System::Windows::Forms::PaintEventHandler(this, &Operador_Buscar_Auto_Form::pictureBox1_Paint);
			// 
			// label20
			// 
			this->label20->AutoSize = true;
			this->label20->Location = System::Drawing::Point(304, 273);
			this->label20->Margin = System::Windows::Forms::Padding(2, 0, 2, 0);
			this->label20->Name = L"label20";
			this->label20->Size = System::Drawing::Size(61, 13);
			this->label20->TabIndex = 44;
			this->label20->Text = L"ID Operario";
			// 
			// label21
			// 
			this->label21->AutoSize = true;
			this->label21->Location = System::Drawing::Point(516, 273);
			this->label21->Margin = System::Windows::Forms::Padding(2, 0, 2, 0);
			this->label21->Name = L"label21";
			this->label21->Size = System::Drawing::Size(87, 13);
			this->label21->TabIndex = 45;
			this->label21->Text = L"Nombre Operario";
			// 
			// tb_Nombre_Operario
			// 
			this->tb_Nombre_Operario->Location = System::Drawing::Point(604, 271);
			this->tb_Nombre_Operario->Margin = System::Windows::Forms::Padding(2, 2, 2, 2);
			this->tb_Nombre_Operario->Name = L"tb_Nombre_Operario";
			this->tb_Nombre_Operario->Size = System::Drawing::Size(89, 20);
			this->tb_Nombre_Operario->TabIndex = 47;
			// 
			// numeric_ID_Operario
			// 
			this->numeric_ID_Operario->Location = System::Drawing::Point(365, 271);
			this->numeric_ID_Operario->Margin = System::Windows::Forms::Padding(2, 2, 2, 2);
			this->numeric_ID_Operario->Name = L"numeric_ID_Operario";
			this->numeric_ID_Operario->Size = System::Drawing::Size(90, 20);
			this->numeric_ID_Operario->TabIndex = 48;
			// 
			// Operador_Buscar_Auto_Form
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->AutoValidate = System::Windows::Forms::AutoValidate::EnablePreventFocusChange;
			this->ClientSize = System::Drawing::Size(1080, 598);
			this->Controls->Add(this->numeric_ID_Operario);
			this->Controls->Add(this->tb_Nombre_Operario);
			this->Controls->Add(this->label21);
			this->Controls->Add(this->label20);
			this->Controls->Add(this->pictureBox1);
			this->Controls->Add(this->numeric_Precio_por_Estacionar);
			this->Controls->Add(this->btn_Anular_Pago);
			this->Controls->Add(this->btn_Procesar_Pago);
			this->Controls->Add(this->btn_Regresar_Formulario);
			this->Controls->Add(this->numeric_Peso_Vehiculo);
			this->Controls->Add(this->numeric_Precio_Base);
			this->Controls->Add(this->label19);
			this->Controls->Add(this->tb_Tiempo_Transcurrido);
			this->Controls->Add(this->label18);
			this->Controls->Add(this->tb_Hora_Salida);
			this->Controls->Add(this->label17);
			this->Controls->Add(this->tb_Fecha_Salida);
			this->Controls->Add(this->label16);
			this->Controls->Add(this->label15);
			this->Controls->Add(this->tb_Hora_Ingreso);
			this->Controls->Add(this->label14);
			this->Controls->Add(this->label13);
			this->Controls->Add(this->tb_Fecha_Entrada);
			this->Controls->Add(this->label12);
			this->Controls->Add(this->btn_Imprimir_Boleta);
			this->Controls->Add(this->btn_Bajar_Espacio);
			this->Controls->Add(this->btn_Obtener_Precio_por_Estacionar);
			this->Controls->Add(this->label11);
			this->Controls->Add(this->tb_DNI);
			this->Controls->Add(this->label10);
			this->Controls->Add(this->label9);
			this->Controls->Add(this->tb_Modelo_Vehiculo);
			this->Controls->Add(this->tb_Placa_Vehiculo);
			this->Controls->Add(this->tb_ID_Espacio);
			this->Controls->Add(this->label8);
			this->Controls->Add(this->label7);
			this->Controls->Add(this->label6);
			this->Controls->Add(this->label5);
			this->Controls->Add(this->label4);
			this->Controls->Add(this->btn_Buscar_Registro);
			this->Controls->Add(this->dataGridView1);
			this->Controls->Add(this->tb_Dato_Busqueda);
			this->Controls->Add(this->label3);
			this->Controls->Add(this->cb_Buscar_Por);
			this->Controls->Add(this->label2);
			this->Controls->Add(this->label1);
			this->Margin = System::Windows::Forms::Padding(2, 2, 2, 2);
			this->Name = L"Operador_Buscar_Auto_Form";
			this->Text = L"Operador_Buscar_Auto_Form";
			this->Load += gcnew System::EventHandler(this, &Operador_Buscar_Auto_Form::Operador_Buscar_Auto_Form_Load);
			this->VisibleChanged += gcnew System::EventHandler(this, &Operador_Buscar_Auto_Form::Operador_Buscar_Auto_Form_VisibleChanged);
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView1))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->numeric_Precio_Base))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->numeric_Peso_Vehiculo))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->numeric_Precio_por_Estacionar))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pictureBox1))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->numeric_ID_Operario))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();

		}
		#pragma endregion
		private: System::Void btn_Regresar_Formulario_Click(System::Object^ sender, System::EventArgs^ e) {

			if (est_bajarPlataformaCompletado == true) {
				// 1. Guardar la respuesta del usuario en la variable 'respuesta'
				System::Windows::Forms::DialogResult respuesta = MessageBox::Show(
					"La plataforma ha sido bajada, tiene que procesar el pago, de lo contrario se anulara. ¿Quiere continuar?",
					"Alerta",
					MessageBoxButtons::YesNo,
					MessageBoxIcon::Warning
				);

				// 2. Evaluar qué botón presionó
				if (respuesta == System::Windows::Forms::DialogResult::Yes) {
					// El usuario hizo clic en "Sí"

					est_pagoAnulado = true;
					anular_Y_Guardar_TicketAnulado_A_registroFin();
				}
				else if (respuesta == System::Windows::Forms::DialogResult::No) {
					// El usuario hizo clic en "No"
					return;
				}
			}

			this->Hide();
			actualizar_grilla();
			limpiar();
			
			FormularioForm->Show();

		}

		


		public: void limpiar() {

			ticket_temporal = nullptr;

			tb_ID_Espacio->Clear();

			tb_Placa_Vehiculo->Clear();
			tb_Modelo_Vehiculo->Clear();

			numeric_Peso_Vehiculo->Value = false;

			tb_Fecha_Entrada->Clear();
			tb_Hora_Ingreso->Clear();

			
			tb_DNI->Clear();

			numeric_Precio_Base->Value = false;

			tb_Fecha_Salida->Clear();
			tb_Hora_Salida->Clear();

			tb_Tiempo_Transcurrido->Clear();

			//tb_Nombre_Operario->Clear();
			//numeric_ID_Operario->Value=false;

		}


		private: System::Void pictureBox1_Paint(System::Object^ sender, System::Windows::Forms::PaintEventArgs^ e) {
			Graphics^ g = e->Graphics;

			int ancho = pictureBox1->Width;
			int alto = pictureBox1->Height;

			// bordes

			g->DrawRectangle(Pens::Black, 0, 0, ancho - 1, alto - 1);
			g->FillRectangle(Brushes::White, 1, 1, ancho - 2, alto - 2);

			array<PointF>^ points = gcnew array<PointF>(100);

			for (int i = 0; i < 100; i++) {
				float x = ancho / 2 + (ancho * 2 / 5 - 10) * Math::Cos(i * 2 * Math::PI / 100);
				float y = alto / 2 + (alto * 2 / 5) * Math::Sin(i * 2 * Math::PI / 100);
				points[i] = PointF(x, y);
			}

			g->DrawLines(Pens::Black, points);

			for (int i = 0; i < 8; i++) {
				float x = ancho / 2 + (ancho * 2 / 5 - 10) * Math::Cos(i * 2 * Math::PI / 8);
				float y = alto / 2 + (alto * 2 / 5) * Math::Sin(i * 2 * Math::PI / 8);

				g->FillRectangle(Brushes::Green, int(x - 10), int(y - 10), 20, 20);

				g->DrawString((i + 1).ToString(), DefaultFont, Brushes::Black, x - 5, y - 5);
			}
		}

		private: System::Void btn_Buscar_Registro_Click(System::Object^ sender, System::EventArgs^ e) {


			int opcion = cb_Buscar_Por->SelectedIndex;

			if (opcion==0) {
				
				if (String::IsNullOrWhiteSpace(tb_Dato_Busqueda->Text)) {
					MessageBox::Show("Debe rellenar el campo con un codigo","Falta Informacion",MessageBoxButtons::OK,MessageBoxIcon::Information);
					return;
				}

				TicketAuto^ ticket_encontrado = controlador_GUI->buscarTicket_codigo(tb_Dato_Busqueda->Text);
				mostrar_datos_registro(ticket_encontrado);
			}
			else if (opcion == 1) {

				if (String::IsNullOrWhiteSpace(tb_Dato_Busqueda->Text)) {
					MessageBox::Show("Debe rellenar el campo con una placa", "Falta Informacion", MessageBoxButtons::OK, MessageBoxIcon::Information);
					return;
				}

				TicketAuto^ ticket_encontrado = controlador_GUI->buscarTicket_placa(tb_Dato_Busqueda->Text);
				mostrar_datos_registro(ticket_encontrado);
			}
			else if (opcion == 2) {
				int numero_dni; 

				if ( !Int32::TryParse(tb_Dato_Busqueda->Text,numero_dni )  || numero_dni< 10000000 || numero_dni> 99999999) {
					MessageBox::Show("Debe rellenar el campo con un dni valido", "Falta Informacion", MessageBoxButtons::OK, MessageBoxIcon::Information);
					return;
				}


				TicketAuto^ ticket_encontrado = controlador_GUI->buscarTicket_dni(numero_dni);
				mostrar_datos_registro(ticket_encontrado);
			}
			else if (opcion == 3) {

				int id_ticket;
				if (!Int32::TryParse(tb_Dato_Busqueda->Text, id_ticket) || id_ticket<0) {
					MessageBox::Show("Debe rellenar el campo con un id valido", "Falta Informacion", MessageBoxButtons::OK, MessageBoxIcon::Information);
					return;
				}

				TicketAuto^ ticket_encontrado = controlador_GUI->buscarTicket(id_ticket);
				mostrar_datos_registro(ticket_encontrado);
			}
			else {
				MessageBox::Show("Seleccione un tipo de busqueda","Aviso",MessageBoxButtons::OK,MessageBoxIcon::Exclamation);
			}



		}


		public: void mostrar_datos_registro(TicketAuto^ ticket_encontrado) {

			if (ticket_encontrado == nullptr) {
				MessageBox::Show("No se logro encontrar lo que esta buscando","Aviso", MessageBoxButtons::OK, MessageBoxIcon::Exclamation);
				return;
			}

			ticket_temporal = ticket_encontrado;

			tb_ID_Espacio->Text = Convert::ToString(ticket_encontrado->id_espacio);
			tb_ID_Espacio->Enabled = false;

			tb_Placa_Vehiculo->Text = Convert::ToString(ticket_encontrado->placa);
			tb_Placa_Vehiculo->Enabled = false;

			tb_Modelo_Vehiculo->Text = Convert::ToString(ticket_encontrado->modeloAuto);
			tb_Modelo_Vehiculo->Enabled = false;

			numeric_Peso_Vehiculo->Value= Convert::ToDecimal(ticket_encontrado->peso);
			numeric_Peso_Vehiculo->Enabled = false;

			tb_Fecha_Entrada->Text = ticket_encontrado->fechaIngreso.ToString("dd/MM/yyyy");
			tb_Fecha_Entrada->Enabled = false;

			tb_Hora_Ingreso->Text = ticket_encontrado->fechaIngreso.ToString("hh:mm tt");
			tb_Hora_Ingreso->Enabled = false;

			if (ticket_encontrado->dni >= 10000000 && ticket_encontrado->dni <= 99999999) {
				tb_DNI->Text = Convert::ToString(ticket_encontrado->dni);
				tb_DNI->Enabled = false;
			}
			else {
				tb_DNI->Clear();
				tb_DNI->Enabled = true;
			}


			numeric_Precio_Base->Value = Convert::ToDecimal(ticket_encontrado->precio);
			numeric_Precio_Base->Enabled = false;

			ticket_encontrado->fechaSalida = DateTime::Now;

			tb_Fecha_Salida->Text = ticket_encontrado->fechaSalida.ToString("dd/MM/yyyy");
			tb_Fecha_Salida->Enabled = false;

			tb_Hora_Salida->Text = ticket_encontrado->fechaSalida.ToString("hh:mm tt");
			tb_Hora_Salida->Enabled = false;

			
			tb_Tiempo_Transcurrido->Text = Convert::ToString(ticket_encontrado->tiempoTranscurrido());
			tb_Tiempo_Transcurrido->Enabled = false;


			
		}



		private: System::Void btn_Obtener_Precio_por_Estacionar_Click(System::Object^ sender, System::EventArgs^ e) {

			if (ticket_temporal == nullptr) {
				MessageBox::Show("Debe seleccionar un ticket antes de continuar", "Aviso", MessageBoxButtons::OK, MessageBoxIcon::Exclamation);
				return;
			}

			 double monto_a_pagar = ticket_temporal->calcularMontoFinal();

			 numeric_Precio_por_Estacionar->Value = (Decimal)monto_a_pagar;
			 numeric_Precio_por_Estacionar->Enabled = false;


		}


		

		private: System::Void btn_Bajar_Espacio_Click(System::Object^ sender, System::EventArgs^ e) {


			if(ticket_temporal == nullptr) {
				MessageBox::Show("No se ha seleccionado un ticket para bajar el espacio", "Aviso", MessageBoxButtons::OK, MessageBoxIcon::Exclamation);
				return;
			}

			try {
				controladorEspacios->solicitarDescensoPlataforma(ticket_temporal->id_espacio);

				if (est_pagoCompletado == false) {
					MessageBox::Show("Se recomienda procesar el pago para finalizar el registro", "Aviso Pago", MessageBoxButtons::OK, MessageBoxIcon::Information);
				}

				est_bajarPlataformaCompletado = true;

				guardarTicket_A_registroFin();


			}
			catch (Exception^e) {
				MessageBox::Show(e->Message,"Error",MessageBoxButtons::OK,MessageBoxIcon::Error);
			}
			
			//guardarTicket_A_registroFin();
			
		}


		private: void guardarTicket_A_registroFin() {

			//Comprobar si el ticket no esta vacio
			Console::WriteLine("Antes de introducirse en el guardado");
			Console::WriteLine("Ticket temporal: {0}, {1},{2},{3}", ticket_temporal->id, ticket_temporal->id_espacio, ticket_temporal->fechaIngreso, ticket_temporal->fechaSalida);

			if (ticket_temporal != nullptr && est_pagoCompletado && est_bajarPlataformaCompletado) {
				
				RegistroFinanciero^ new_regFin = gcnew RegistroFinanciero();

				nombreOperaro= tb_Nombre_Operario->Text;
				idOperario = Convert::ToInt32(numeric_ID_Operario->Value);
				//Comprobar si el ticket no esta vacio
				Console::WriteLine("Antes de generar el registro financiero");
				Console::WriteLine("Ticket temporal: {0}, {1},{2},{3}", ticket_temporal->id,ticket_temporal->id_espacio, ticket_temporal->fechaIngreso, ticket_temporal->fechaSalida);

				new_regFin=new_regFin->GenerarRegistroDesdeTicket(ticket_temporal, idOperario,nombreOperaro,true);

				//vamos a comprobar si logro generar el registro financiero correctamente
				Console::WriteLine("{0},{1},{2}",new_regFin->monto_total, new_regFin->id_Ticket, new_regFin->id_espacio);

				
				controladorFinansas->agregarRegistroFin(new_regFin);
				Console::WriteLine("Se agrego");
				Console::WriteLine("{0},{1},{2},{3}",new_regFin->id_registro, new_regFin->monto_total, new_regFin->id_Ticket, new_regFin->id_espacio);



				controlador_GUI->eliminarTicket(ticket_temporal->id);
				Console::WriteLine("Se elimino el ticket");


				controladorEspacios->DesocuparEspacio(ticket_temporal->id_espacio);
				actualizar_grilla();

				MessageBox::Show("Se logro registrar el pago del vehiculo", "Aviso Pago", MessageBoxButtons::OK, MessageBoxIcon::Information);
				

				est_pagoCompletado = false;
				est_bajarPlataformaCompletado = false;
				ticket_temporal = nullptr;
				
			}

		}


		private: void anular_Y_Guardar_TicketAnulado_A_registroFin() {


			if (ticket_temporal != nullptr && est_pagoAnulado && est_bajarPlataformaCompletado) {

				RegistroFinanciero^ new_regFin = gcnew RegistroFinanciero();

				nombreOperaro = tb_Nombre_Operario->Text;
				idOperario = Convert::ToInt32(numeric_ID_Operario->Value);




				new_regFin->GenerarRegistroDesdeTicket(ticket_temporal, idOperario, nombreOperaro, false);

				controladorFinansas->agregarRegistroFin(new_regFin);

				controlador_GUI->eliminarTicket(ticket_temporal->id);

				controladorEspacios->DesocuparEspacio(ticket_temporal->id_espacio);
				actualizar_grilla();

				MessageBox::Show("Se guardo que el pago se anulo", "Aviso Pago", MessageBoxButtons::OK, MessageBoxIcon::Information);

				est_pagoAnulado = false;
				est_bajarPlataformaCompletado = false;
				ticket_temporal = nullptr;

			}



		}

		private: System::Void btn_Anular_Pago_Click(System::Object^ sender, System::EventArgs^ e) {

			if (ticket_temporal == nullptr) {
				MessageBox::Show("Debe seleccionar un ticket antes de continuar", "Aviso", MessageBoxButtons::OK, MessageBoxIcon::Exclamation);
				return;
			}


			if (String::IsNullOrWhiteSpace(tb_Nombre_Operario->Text) || numeric_ID_Operario->Value <= 0) {
				MessageBox::Show("Por favor, primero rellene su nombre y su ID de operario, y luego intente procesar el pago otra vez", "Falta Informacion", MessageBoxButtons::OK, MessageBoxIcon::Information);
				return;
			}

			est_pagoAnulado = true;

			if (est_bajarPlataformaCompletado == false) {
				MessageBox::Show("Se recomienda bajar la plataforma para terminar", "Aviso Pago", MessageBoxButtons::OK, MessageBoxIcon::Information);
			}

			anular_Y_Guardar_TicketAnulado_A_registroFin();

		}


		private: System::Void btn_Procesar_Pago_Click(System::Object^ sender, System::EventArgs^ e) {

			if (ticket_temporal == nullptr) {
				MessageBox::Show("Debe seleccionar un ticket antes de continuar", "Aviso", MessageBoxButtons::OK, MessageBoxIcon::Exclamation);
				return;
			}


			if ( String::IsNullOrWhiteSpace(tb_Nombre_Operario->Text) || numeric_ID_Operario->Value <= 0) {
				MessageBox::Show("Por favor, primero rellene su nombre y su ID de operario", "Falta Informacion", MessageBoxButtons::OK, MessageBoxIcon::Information);
				return;
			}

			est_pagoCompletado = true;

			if (est_bajarPlataformaCompletado == false) {
				MessageBox::Show("Se recomienda bajar la plataforma para finalizar el registro", "Aviso Pago", MessageBoxButtons::OK, MessageBoxIcon::Information);
			}

			guardarTicket_A_registroFin();

		}


		private: void actualizar_grilla() {

			List<TicketAuto^>^ tickets = controlador_GUI->listarTickets();

			dataGridView1->Rows->Clear();


			for each (TicketAuto ^ ticket in tickets) {

				String^ valueDNI;
				//valor DNI si no se coloca
				if (ticket->dni != 0 && ticket->dni >= 10000000 && ticket->dni <= 99999999) {
					valueDNI = ticket->dni.ToString();
				}
				else {
					valueDNI = "No introducido";
				}


				int indiceFila = dataGridView1->Rows->Add();
				DataGridViewRow^ fila = dataGridView1->Rows[indiceFila];

				fila->Cells["Column_ID_Ticket"]->Value = ticket->id;
				fila->Cells["Colum_Codigo_B"]->Value = ticket->codigoBarras;
				fila->Cells["Colum_Espacio_ID"]->Value = ticket->id_espacio;
				fila->Cells["Colum_Placa"]->Value = ticket->placa;
				fila->Cells["Colum_Modelo"]->Value = ticket->modeloAuto;
				fila->Cells["Colum_DNI"]->Value = valueDNI;
				fila->Cells["Colum_Peso"]->Value = ticket->peso;
				fila->Cells["Colum_Precio_Base"]->Value = ticket->precio;
				//fila->Cells["Colum_Tiempo_Transcurrido"]->Value = valueDNI;
			}


		}
		


		private: System::Void Operador_Buscar_Auto_Form_Load(System::Object^ sender, System::EventArgs^ e) {
			actualizar_grilla();
			limpiar();


		}

		private: System::Void Operador_Buscar_Auto_Form_VisibleChanged(System::Object^ sender, System::EventArgs^ e) {
			actualizar_grilla();
		}
	};
}
