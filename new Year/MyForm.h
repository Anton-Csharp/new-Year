#pragma once

namespace NewYearQuiz {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;
	using namespace System::Drawing::Drawing2D;

	public ref class MyForm : public System::Windows::Forms::Form
	{
	public:
		MyForm(void)
		{
			this->Load += gcnew System::EventHandler(
				this, &MyForm::MyForm_Load);
			InitializeComponent();
		}

	protected:
		~MyForm()
		{
			if (components)
			{
				delete components;
			}
		}

	private:
		System::ComponentModel::IContainer^ components;
		System::Windows::Forms::Panel^ pnlTopBar;
		System::Windows::Forms::Label^ lblTitle;
		System::Windows::Forms::Label^ lblProgress;
		System::Windows::Forms::Label^ lblScore;
		System::Windows::Forms::Panel^ pnlQuestionCard;
		System::Windows::Forms::Label^ lblQuestion;
		System::Windows::Forms::Button^ btnAnswer1;
		System::Windows::Forms::Button^ btnAnswer2;
		System::Windows::Forms::Button^ btnAnswer3;
		System::Windows::Forms::Button^ btnAnswer4;
		System::Windows::Forms::Button^ btnNext;
		System::Windows::Forms::Timer^ snowTimer;

		array<String^>^ questionTexts;
		array<array<String^>^>^ answerOptions;
		array<int>^ correctAnswers;
		int currentQuestion = 0;
		int score = 0;
		bool answered = false;

		array<Point>^ snowflakes;
		Random^ rand = gcnew Random();

#pragma region Windows Form Designer generated code
		void InitializeComponent(void)
		{
			this->components = (gcnew System::ComponentModel::Container());
			this->pnlTopBar = (gcnew System::Windows::Forms::Panel());
			this->lblTitle = (gcnew System::Windows::Forms::Label());
			this->lblProgress = (gcnew System::Windows::Forms::Label());
			this->lblScore = (gcnew System::Windows::Forms::Label());
			this->pnlQuestionCard = (gcnew System::Windows::Forms::Panel());
			this->lblQuestion = (gcnew System::Windows::Forms::Label());
			this->btnAnswer1 = (gcnew System::Windows::Forms::Button());
			this->btnAnswer2 = (gcnew System::Windows::Forms::Button());
			this->btnAnswer3 = (gcnew System::Windows::Forms::Button());
			this->btnAnswer4 = (gcnew System::Windows::Forms::Button());
			this->btnNext = (gcnew System::Windows::Forms::Button());
			this->snowTimer = (gcnew System::Windows::Forms::Timer(this->components));
			this->pnlTopBar->SuspendLayout();
			this->pnlQuestionCard->SuspendLayout();
			this->SuspendLayout();

			// 
			// pnlTopBar
			// 
			this->pnlTopBar->BackColor = System::Drawing::Color::FromArgb(26, 22, 48);
			this->pnlTopBar->Controls->Add(this->lblScore);
			this->pnlTopBar->Controls->Add(this->lblProgress);
			this->pnlTopBar->Controls->Add(this->lblTitle);
			this->pnlTopBar->Dock = System::Windows::Forms::DockStyle::Top;
			this->pnlTopBar->Location = System::Drawing::Point(0, 0);
			this->pnlTopBar->Name = L"pnlTopBar";
			this->pnlTopBar->Size = System::Drawing::Size(1000, 62);
			this->pnlTopBar->TabIndex = 0;
			this->pnlTopBar->Paint += gcnew System::Windows::Forms::PaintEventHandler(this, &MyForm::pnlTopBar_Paint);

			// 
			// lblTitle
			// 
			this->lblTitle->AutoSize = true;
			this->lblTitle->Font = (gcnew System::Drawing::Font(L"Consolas", 14, System::Drawing::FontStyle::Bold));
			this->lblTitle->ForeColor = System::Drawing::Color::FromArgb(245, 200, 65);
			this->lblTitle->Location = System::Drawing::Point(25, 19);
			this->lblTitle->Name = L"lblTitle";
			this->lblTitle->Size = System::Drawing::Size(240, 22);
			this->lblTitle->TabIndex = 0;
			this->lblTitle->Text = L"🎄 Новогодняя викторина";

			// 
			// lblProgress
			// 
			this->lblProgress->AutoSize = true;
			this->lblProgress->Font = (gcnew System::Drawing::Font(L"Consolas", 13, System::Drawing::FontStyle::Bold));
			this->lblProgress->ForeColor = System::Drawing::Color::White;
			this->lblProgress->Location = System::Drawing::Point(415, 20);
			this->lblProgress->Name = L"lblProgress";
			this->lblProgress->Size = System::Drawing::Size(170, 20);
			this->lblProgress->TabIndex = 1;
			this->lblProgress->Text = L"❄ Вопрос 1 / 10";

			// 
			// lblScore
			// 
			this->lblScore->AutoSize = true;
			this->lblScore->Font = (gcnew System::Drawing::Font(L"Consolas", 14, System::Drawing::FontStyle::Bold));
			this->lblScore->ForeColor = System::Drawing::Color::FromArgb(245, 200, 65);
			this->lblScore->Location = System::Drawing::Point(845, 19);
			this->lblScore->Name = L"lblScore";
			this->lblScore->Size = System::Drawing::Size(120, 22);
			this->lblScore->TabIndex = 2;
			this->lblScore->Text = L"★ Очки: 0";

			// 
			// pnlQuestionCard
			// 
			this->pnlQuestionCard->BackColor = System::Drawing::Color::FromArgb(28, 25, 56);
			this->pnlQuestionCard->Controls->Add(this->lblQuestion);
			this->pnlQuestionCard->Location = System::Drawing::Point(90, 95);
			this->pnlQuestionCard->Name = L"pnlQuestionCard";
			this->pnlQuestionCard->Size = System::Drawing::Size(820, 145);
			this->pnlQuestionCard->TabIndex = 1;
			this->pnlQuestionCard->Paint += gcnew System::Windows::Forms::PaintEventHandler(this, &MyForm::pnlQuestionCard_Paint);

			// 
			// lblQuestion
			// 
			this->lblQuestion->BackColor = System::Drawing::Color::Transparent;
			this->lblQuestion->Font = (gcnew System::Drawing::Font(L"Consolas", 15, System::Drawing::FontStyle::Bold));
			this->lblQuestion->ForeColor = System::Drawing::Color::White;
			this->lblQuestion->Location = System::Drawing::Point(20, 15);
			this->lblQuestion->Name = L"lblQuestion";
			this->lblQuestion->Size = System::Drawing::Size(780, 115);
			this->lblQuestion->TabIndex = 0;
			this->lblQuestion->Text = L"Текст вопроса";
			this->lblQuestion->TextAlign = System::Drawing::ContentAlignment::MiddleCenter;

			// 
			// btnAnswer1
			// 
			this->btnAnswer1->BackColor = System::Drawing::Color::FromArgb(30, 28, 64);
			this->btnAnswer1->Cursor = System::Windows::Forms::Cursors::Hand;
			this->btnAnswer1->FlatAppearance->BorderSize = 0;
			this->btnAnswer1->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			this->btnAnswer1->Font = (gcnew System::Drawing::Font(L"Consolas", 13, System::Drawing::FontStyle::Bold));
			this->btnAnswer1->ForeColor = System::Drawing::Color::White;
			this->btnAnswer1->Location = System::Drawing::Point(90, 275);
			this->btnAnswer1->Name = L"btnAnswer1";
			this->btnAnswer1->Size = System::Drawing::Size(395, 72);
			this->btnAnswer1->TabIndex = 2;
			this->btnAnswer1->Text = L"A. Вариант 1";
			this->btnAnswer1->UseVisualStyleBackColor = false;
			this->btnAnswer1->Click += gcnew System::EventHandler(this, &MyForm::btnAnswer1_Click);
			this->btnAnswer1->Paint += gcnew System::Windows::Forms::PaintEventHandler(this, &MyForm::AnswerButton_Paint);

			// 
			// btnAnswer2
			// 
			this->btnAnswer2->BackColor = System::Drawing::Color::FromArgb(30, 28, 64);
			this->btnAnswer2->Cursor = System::Windows::Forms::Cursors::Hand;
			this->btnAnswer2->FlatAppearance->BorderSize = 0;
			this->btnAnswer2->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			this->btnAnswer2->Font = (gcnew System::Drawing::Font(L"Consolas", 13, System::Drawing::FontStyle::Bold));
			this->btnAnswer2->ForeColor = System::Drawing::Color::White;
			this->btnAnswer2->Location = System::Drawing::Point(515, 275);
			this->btnAnswer2->Name = L"btnAnswer2";
			this->btnAnswer2->Size = System::Drawing::Size(395, 72);
			this->btnAnswer2->TabIndex = 3;
			this->btnAnswer2->Text = L"B. Вариант 2";
			this->btnAnswer2->UseVisualStyleBackColor = false;
			this->btnAnswer2->Click += gcnew System::EventHandler(this, &MyForm::btnAnswer2_Click);
			this->btnAnswer2->Paint += gcnew System::Windows::Forms::PaintEventHandler(this, &MyForm::AnswerButton_Paint);

			// 
			// btnAnswer3
			// 
			this->btnAnswer3->BackColor = System::Drawing::Color::FromArgb(30, 28, 64);
			this->btnAnswer3->Cursor = System::Windows::Forms::Cursors::Hand;
			this->btnAnswer3->FlatAppearance->BorderSize = 0;
			this->btnAnswer3->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			this->btnAnswer3->Font = (gcnew System::Drawing::Font(L"Consolas", 13, System::Drawing::FontStyle::Bold));
			this->btnAnswer3->ForeColor = System::Drawing::Color::White;
			this->btnAnswer3->Location = System::Drawing::Point(90, 370);
			this->btnAnswer3->Name = L"btnAnswer3";
			this->btnAnswer3->Size = System::Drawing::Size(395, 72);
			this->btnAnswer3->TabIndex = 4;
			this->btnAnswer3->Text = L"C. Вариант 3";
			this->btnAnswer3->UseVisualStyleBackColor = false;
			this->btnAnswer3->Click += gcnew System::EventHandler(this, &MyForm::btnAnswer3_Click);
			this->btnAnswer3->Paint += gcnew System::Windows::Forms::PaintEventHandler(this, &MyForm::AnswerButton_Paint);

			// 
			// btnAnswer4
			// 
			this->btnAnswer4->BackColor = System::Drawing::Color::FromArgb(30, 28, 64);
			this->btnAnswer4->Cursor = System::Windows::Forms::Cursors::Hand;
			this->btnAnswer4->FlatAppearance->BorderSize = 0;
			this->btnAnswer4->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			this->btnAnswer4->Font = (gcnew System::Drawing::Font(L"Consolas", 13, System::Drawing::FontStyle::Bold));
			this->btnAnswer4->ForeColor = System::Drawing::Color::White;
			this->btnAnswer4->Location = System::Drawing::Point(515, 370);
			this->btnAnswer4->Name = L"btnAnswer4";
			this->btnAnswer4->Size = System::Drawing::Size(395, 72);
			this->btnAnswer4->TabIndex = 5;
			this->btnAnswer4->Text = L"D. Вариант 4";
			this->btnAnswer4->UseVisualStyleBackColor = false;
			this->btnAnswer4->Click += gcnew System::EventHandler(this, &MyForm::btnAnswer4_Click);
			this->btnAnswer4->Paint += gcnew System::Windows::Forms::PaintEventHandler(this, &MyForm::AnswerButton_Paint);

			// 
			// btnNext
			// 
			this->btnNext->BackColor = System::Drawing::Color::FromArgb(65, 60, 95);
			this->btnNext->Cursor = System::Windows::Forms::Cursors::Hand;
			this->btnNext->Enabled = false;
			
				this->btnNext->FlatAppearance->BorderSize = 0;
			this->btnNext->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			this->btnNext->Font = (gcnew System::Drawing::Font(L"Consolas", 12, System::Drawing::FontStyle::Bold));
			this->btnNext->ForeColor = System::Drawing::Color::White;
			this->btnNext->Location = System::Drawing::Point(660, 480);
			this->btnNext->Name = L"btnNext";
			this->btnNext->Size = System::Drawing::Size(250, 50);
			this->btnNext->TabIndex = 6;
			this->btnNext->Text = L"Следующий вопрос →";
			this->btnNext->UseVisualStyleBackColor = false;
			this->btnNext->Click += gcnew System::EventHandler(this, &MyForm::btnNext_Click);
			this->btnNext->Paint += gcnew System::Windows::Forms::PaintEventHandler(this, &MyForm::NextButton_Paint);
			//
			// snowTimer
			//
			this->snowTimer->Enabled = false;
			this->snowTimer->Interval = 45;
			this->snowTimer->Tick += gcnew System::EventHandler(this, &MyForm::snowTimer_Tick);
			//
			// MyForm
			//
			this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->BackColor = System::Drawing::Color::FromArgb(18, 15, 32);
			this->ClientSize = System::Drawing::Size(1000, 640);
			this->Controls->Add(this->btnNext);
			this->Controls->Add(this->btnAnswer4);
			this->Controls->Add(this->btnAnswer3);
			this->Controls->Add(this->btnAnswer2);
			this->Controls->Add(this->btnAnswer1);
			this->Controls->Add(this->pnlQuestionCard);
			this->Controls->Add(this->pnlTopBar);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
			this->MaximizeBox = false;
			this->Name = L"MyForm";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
			this->Text = L"Новогодняя викторина";
			this->Paint += gcnew System::Windows::Forms::PaintEventHandler(this, &MyForm::MyForm_Paint);
			this->pnlTopBar->ResumeLayout(false);
			this->pnlTopBar->PerformLayout();
			this->pnlQuestionCard->ResumeLayout(false);
			this->ResumeLayout(false);
		}
#pragma endregion
		private: System::Void MyForm_Load(
			System::Object^ sender, System::EventArgs^ e)
		{
			this->DoubleBuffered = true;
			InitSnow();
			InitQuestions();
			LoadQuestion(0);
			snowTimer->Start();
		}
		void InitQuestions()
		{
			questionTexts = gcnew array<String^>{
				L"1. Какой царь издал указ праздновать Новый год 1 января и украшать дома хвойными ветвями?",
					L"2. Как зовут внучку и главную помощницу Деда Мороза?",
					L"3. В какой стране появилась традиция наряжать рождественскую ёлку?",
					L"4. Какой фрукт стал главным ароматом Нового года?",
					L"5. Сколько ударов делают куранты на Спасской башне в полночь?",
					L"6. Из чего по традиции лепят нос снеговику?",
					L"7. Как называется салат, без которого сложно представить новогодний стол?",
					L"8. Какой транспорт использует Дед Мороз в русских сказках?",
					L"9. В каком месяце наступает Старый Новый год?",
					L"10. Что принято загадывать под бой курантов?"
			};
			answerOptions = gcnew array<array<String^>^>{
				gcnew array<String^>{ L"A. Иван Грозный", L"B. Пётр I", L"C. Екатерина II", L"D. Николай II" },
					gcnew array<String^>{ L"A. Василиса", L"B. Забава", L"C. Снегурочка", L"D. Алёнушка" },
					gcnew array<String^>{ L"A. Германия", L"B. Франция", L"C. Норвегия", L"D. Англия" },
					gcnew array<String^>{ L"A. Апельсин", L"B. Ананас", L"C. Гранат", L"D. Мандарин" },
					gcnew array<String^>{ L"A. 10 ударов", L"B. 12 ударов", L"C. 24 удара", L"D. 60 ударов" },
					gcnew array<String^>{ L"A. Из огурца", L"B. Из шишки", L"C. Из морковки", L"D. Из картошки" },
					gcnew array<String^>{ L"A. Цезарь", L"B. Греческий", L"C. Оливье", L"D. Винегрет" },
					gcnew array<String^>{ L"A. Тройка лошадей", L"B. Оленья упряжка", L"C. Печь", L"D. Ковёр-самолёт" },
					gcnew array<String^>{ L"A. В декабре", L"B. В январе", L"C. В феврале", L"D. В марте" },
					gcnew array<String^>{ L"A. Загадку", L"B. Песню", L"C. Желание", L"D. Сказку" }
			};
			correctAnswers = gcnew array<int>{ 2, 3, 1, 4, 2, 3, 3, 1, 2, 3 };

		}
		void LoadQuestion(int index)
		{
			answered = false;
			Color defaultBtnColor = Color::FromArgb(30, 28, 64);
			btnAnswer1->BackColor = defaultBtnColor;
			btnAnswer2->BackColor = defaultBtnColor;
			btnAnswer3->BackColor = defaultBtnColor;
			btnAnswer4->BackColor = defaultBtnColor;
			btnAnswer1->Text = answerOptions[index][0];
			btnAnswer2->Text = answerOptions[index][1];
			btnAnswer3->Text = answerOptions[index][2];
			btnAnswer4->Text = answerOptions[index][3];
			lblQuestion->Text = questionTexts[index];
			lblProgress->Text = L"❄ Вопрос " + (index + 1).ToString() + L" / 10";
			lblScore->Text = L"★ Очки: " + score.ToString();
			btnNext->Enabled = false;
			btnNext->BackColor = Color::FromArgb(65, 60, 95);
			btnNext->Text = (index == 9) ? L"Завершить игру →" : L"Следующий вопрос →";
			btnAnswer1->Invalidate();
			btnAnswer2->Invalidate();
			btnAnswer3->Invalidate();
			btnAnswer4->Invalidate();
			btnNext->Invalidate();
		}
		void CheckAnswer(int chosenButtonNumber, Button^ clickedButton)
		{
			if (answered == true) return;
			answered = true;
			int rightAnswer = correctAnswers[currentQuestion];
			Color greenColor = Color::FromArgb(39, 174, 96);
			Color redColor = Color::FromArgb(192, 57, 43);
			clickedButton->BackgroundImage = nullptr;
			if (chosenButtonNumber == rightAnswer)
			{
				clickedButton->BackColor = greenColor;
				score = score + 10;
				lblScore->Text = L"★ Очки: " + score.ToString();
			}
			else
			{
				clickedButton->BackColor = redColor;
				if (rightAnswer == 1) { btnAnswer1->BackgroundImage = nullptr; btnAnswer1->BackColor = greenColor; }
				if (rightAnswer == 2) { btnAnswer2->BackgroundImage = nullptr; btnAnswer2->BackColor = greenColor; }
				if (rightAnswer == 3) { btnAnswer3->BackgroundImage = nullptr; btnAnswer3->BackColor = greenColor; }
				if (rightAnswer == 4) { btnAnswer4->BackgroundImage = nullptr; btnAnswer4->BackColor = greenColor; }
			}
			btnNext->Enabled = true;
			btnNext->BackColor = Color::FromArgb(192, 57, 43);
			btnAnswer1->Invalidate();
			btnAnswer2->Invalidate();
			btnAnswer3->Invalidate();
			btnAnswer4->Invalidate();
			btnNext->Invalidate();
		}
	private: System::Void btnAnswer1_Click(System::Object^ sender, System::EventArgs^ e) {
		CheckAnswer(1, btnAnswer1);
	}
	private: System::Void btnAnswer2_Click(System::Object^ sender, System::EventArgs^ e) {
		CheckAnswer(2, btnAnswer2);
	}
	private: System::Void btnAnswer3_Click(System::Object^ sender, System::EventArgs^ e) {
		CheckAnswer(3, btnAnswer3);
	}
	private: System::Void btnAnswer4_Click(System::Object^ sender, System::EventArgs^ e) {
		CheckAnswer(4, btnAnswer4);
	}
	private: System::Void btnNext_Click(System::Object^ sender, System::EventArgs^ e) {
		currentQuestion = currentQuestion + 1;
		if (currentQuestion < 10)
		{
			LoadQuestion(currentQuestion);
		}
		else
		{
			System::Windows::Forms::DialogResult res = MessageBox::Show(
				L"🎄 С Новым годом! Вы прошли викторину!\nВаш результат: " + score.ToString() + L" из 100 очков.\n\nСыграть ещё раз?",
				L"Новогодняя викторина — Итоги",
				MessageBoxButtons::YesNo,
				MessageBoxIcon::Information
			);
			if (res == System::Windows::Forms::DialogResult::Yes)
			{
				currentQuestion = 0;
				score = 0;
				LoadQuestion(0);
			}
			else
			{
				Application::Exit();
			}
		}
	}
		   void InitSnow()
		   {
			   snowflakes = gcnew array<Point>(50);

			   for (int i = 0; i < snowflakes->Length; i++)
			   {
				   snowflakes[i] = Point(rand->Next(0, 1000), rand->Next(0, 640));
			   }
		   }
	private: System::Void snowTimer_Tick(System::Object^ sender, System::EventArgs^ e) {
		if (snowflakes == nullptr) return;
		for (int i = 0; i < snowflakes->Length; i++)
		{
			int newY = snowflakes[i].Y + 3;
			int newX = snowflakes[i].X + rand->Next(-1, 2);
			if (newY > this->ClientSize.Height)
			{
				newY = 62;
				newX = rand->Next(0, this->ClientSize.Width);
			}
			snowflakes[i] = Point(newX, newY);
		}
		this->Invalidate();
	}
		   void DrawPixel(Graphics^ g, Brush^ brush, int gridX, int gridY, int w, int h, int pxSize)
		   {
			   g->FillRectangle(brush, gridX * pxSize, gridY * pxSize, w * pxSize, h * pxSize);
		   }
	private: System::Void MyForm_Paint(System::Object^ sender, System::Windows::Forms::PaintEventArgs^ e) {
		Graphics^ g = e->Graphics;
		g->InterpolationMode = InterpolationMode::NearestNeighbor;
		int px = 6;
		int cols = this->ClientSize.Width / px + 2;
		int rows = this->ClientSize.Height / px + 2;
		SolidBrush^ moonBrush = gcnew SolidBrush(Color::FromArgb(255, 245, 190));
		int mx = cols - 24;
		int my = 13;
		DrawPixel(g, moonBrush, mx + 3, my, 6, 12, px);
		DrawPixel(g, moonBrush, mx + 1, my + 2, 10, 8, px);
		DrawPixel(g, moonBrush, mx, my + 4, 12, 4, px);
		if (snowflakes != nullptr)
		{
			for each (Point pt in snowflakes)
			{
				g->FillRectangle(Brushes::White, pt.X, pt.Y, px, px);
			}
		}
		SolidBrush^ hillBack = gcnew SolidBrush(Color::FromArgb(185, 205, 235));
		SolidBrush^ hillFront = gcnew SolidBrush(Color::FromArgb(230, 240, 255));
		DrawPixel(g, hillBack, 0, rows - 20, cols / 2, 20, px);
		DrawPixel(g, hillBack, cols / 2, rows - 24, cols / 2 + 2, 24, px);
		DrawPixel(g, hillFront, 0, rows - 14, cols + 2, 14, px);
		int tx = cols - 28;
		int ty = rows - 44;
		SolidBrush^ woodBrush = gcnew SolidBrush(Color::FromArgb(105, 60, 30));
		SolidBrush^ treeDark = gcnew SolidBrush(Color::FromArgb(25, 115, 45));
		SolidBrush^ treeLight = gcnew SolidBrush(Color::FromArgb(45, 165, 65));
		SolidBrush^ goldBrush = gcnew SolidBrush(Color::FromArgb(255, 215, 0));
		DrawPixel(g, woodBrush, tx + 7, ty + 26, 3, 5, px);
		DrawPixel(g, goldBrush, tx + 8, ty - 2, 1, 3, px);
		DrawPixel(g, goldBrush, tx + 7, ty - 1, 3, 1, px);
		for (int i = 0; i < 26; i++)
		{
			int halfWidth = (i % 8) + (i / 4) + 1;
			Brush^ brush = (i % 2 == 0) ? treeLight : treeDark;
			DrawPixel(g, brush, tx + 8 - halfWidth, ty + i, halfWidth * 2 + 1, 1, px);
		}
		DrawPixel(g, Brushes::Red, tx + 6, ty + 9, 1, 1, px);
		DrawPixel(g, goldBrush, tx + 10, ty + 13, 1, 1, px);
		DrawPixel(g, Brushes::Red, tx + 5, ty + 19, 1, 1, px);
		DrawPixel(g, goldBrush, tx + 11, ty + 22, 1, 1, px);
	}
		   void DrawPixelBorder(Graphics^ g, int w, int h, int b, Color outerCol, Color innerCol)
		   {
			   SolidBrush^ outer = gcnew SolidBrush(outerCol);
			   SolidBrush^ inner = gcnew SolidBrush(innerCol);
			   g->FillRectangle(outer, 0, 0, w, b);
			   g->FillRectangle(outer, 0, h - b, w, b);
			   g->FillRectangle(outer, 0, 0, b, h);
			   g->FillRectangle(outer, w - b, 0, b, h);
			   g->FillRectangle(inner, b, b, w - b * 2, b / 2);
			   g->FillRectangle(inner, b, b, b / 2, h - b * 2);
		   }
	private: System::Void pnlTopBar_Paint(System::Object^ sender, System::Windows::Forms::PaintEventArgs^ e) {
		SolidBrush^ gold = gcnew SolidBrush(Color::FromArgb(235, 185, 55));
		e->Graphics->FillRectangle(gold, 0, pnlTopBar->Height - 4, pnlTopBar->Width, 4);
	}
	private: System::Void pnlQuestionCard_Paint(System::Object^ sender, System::Windows::Forms::PaintEventArgs^ e) {
		DrawPixelBorder(e->Graphics, pnlQuestionCard->Width, pnlQuestionCard->Height, 4,
			Color::FromArgb(235, 185, 55), Color::FromArgb(165, 115, 25));
	}
	private: System::Void AnswerButton_Paint(System::Object^ sender, System::Windows::Forms::PaintEventArgs^ e) {
		Button^ btn = safe_cast<Button^>(sender);
		Graphics^ g = e->Graphics;
		g->Clear(btn->BackColor);
		DrawPixelBorder(g, btn->Width, btn->Height, 4,
			Color::FromArgb(235, 185, 55), Color::FromArgb(165, 115, 25));
		TextRenderer::DrawText(
			g, btn->Text, btn->Font,
			System::Drawing::Rectangle(20, 0, btn->Width - 30, btn->Height),
			Color::White,
			TextFormatFlags::VerticalCenter | TextFormatFlags::Left
		);
	}
	private: System::Void NextButton_Paint(System::Object^ sender, System::Windows::Forms::PaintEventArgs^ e) {
		Button^ btn = safe_cast<Button^>(sender);
		Graphics^ g = e->Graphics;
		g->Clear(btn->BackColor);
		Color border = btn->Enabled ? Color::FromArgb(235, 185, 55) : Color::FromArgb(110, 105, 140);
		DrawPixelBorder(g, btn->Width, btn->Height, 3, border, Color::FromArgb(120, 40, 35));
		TextRenderer::DrawText(
			g, btn->Text, btn->Font,
			System::Drawing::Rectangle(0, 0, btn->Width, btn->Height),
			Color::White,
			TextFormatFlags::VerticalCenter | TextFormatFlags::HorizontalCenter
		);
	}
	};
}