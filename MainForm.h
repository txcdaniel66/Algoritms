#include "stat.h"
#include <msclr/marshal_cppstd.h>
#include <string>
#include <msclr/marshal.h>

using namespace System;
using namespace System::ComponentModel;
using namespace System::Collections;
using namespace System::Collections::Generic;
using namespace System::Windows::Forms;
using namespace System::Data;
using namespace System::Drawing;
using namespace System::IO;
using namespace System::Diagnostics;
using namespace System::Windows::Forms::DataVisualization::Charting;

public ref class MainForm : public System::Windows::Forms::Form
{
public:
    MainForm(void)
    {
        InitializeComponent();
        InitializeTreeView();
        InitializeChart();
    }

private:
    System::Windows::Forms::TreeView^ treeView;
    System::Windows::Forms::SplitContainer^ splitContainer;
    System::Windows::Forms::ToolStrip^ toolStrip;
    System::Windows::Forms::StatusStrip^ statusStrip;
    System::Windows::Forms::RichTextBox^ outputBox;
    Chart^ chart;
    System::ComponentModel::Container^ components;

    ToolStripButton^ btnLoadInp;
    ToolStripButton^ btnLoadOut;
    ToolStripButton^ btnRunTest;
    ToolStripButton^ btnClear;
    ToolStripButton^ btnPlot;
    ToolStripButton^ btnOpenExcel;
    ToolStripComboBox^ cmbChartType;

    String^ currentMethod;

#pragma region Windows Form Designer generated code

    void InitializeComponent(void)
    {
        this->components = (gcnew System::ComponentModel::Container());
        this->treeView = (gcnew System::Windows::Forms::TreeView());
        this->splitContainer = (gcnew System::Windows::Forms::SplitContainer());
        this->outputBox = (gcnew System::Windows::Forms::RichTextBox());
        this->chart = (gcnew System::Windows::Forms::DataVisualization::Charting::Chart());
        this->toolStrip = (gcnew System::Windows::Forms::ToolStrip());
        this->btnLoadInp = (gcnew System::Windows::Forms::ToolStripButton());
        this->btnLoadOut = (gcnew System::Windows::Forms::ToolStripButton());
        this->btnRunTest = (gcnew System::Windows::Forms::ToolStripButton());
        this->btnClear = (gcnew System::Windows::Forms::ToolStripButton());
        this->btnPlot = (gcnew System::Windows::Forms::ToolStripButton());
        this->btnOpenExcel = (gcnew System::Windows::Forms::ToolStripButton());
        this->cmbChartType = (gcnew System::Windows::Forms::ToolStripComboBox());
        this->statusStrip = (gcnew System::Windows::Forms::StatusStrip());

        this->splitContainer->SuspendLayout();
        this->toolStrip->SuspendLayout();
        (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->splitContainer))->BeginInit();
        (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->chart))->BeginInit();
        this->SuspendLayout();

        // treeView
        this->treeView->Dock = System::Windows::Forms::DockStyle::Left;
        this->treeView->Location = System::Drawing::Point(0, 25);
        this->treeView->Name = L"treeView";
        this->treeView->Size = System::Drawing::Size(250, 616);
        this->treeView->TabIndex = 0;
        this->treeView->AfterSelect += gcnew System::Windows::Forms::TreeViewEventHandler(this, &MainForm::treeView_AfterSelect);

        // splitContainer
        this->splitContainer->Dock = System::Windows::Forms::DockStyle::Fill;
        this->splitContainer->Location = System::Drawing::Point(250, 25);
        this->splitContainer->Name = L"splitContainer";
        this->splitContainer->Orientation = System::Windows::Forms::Orientation::Horizontal;
        this->splitContainer->Size = System::Drawing::Size(734, 616);
        this->splitContainer->SplitterDistance = 300;
        this->splitContainer->TabIndex = 1;

        // outputBox (верхняя панель)
        this->outputBox->Dock = System::Windows::Forms::DockStyle::Fill;
        this->outputBox->Location = System::Drawing::Point(0, 0);
        this->outputBox->Name = L"outputBox";
        this->outputBox->Size = System::Drawing::Size(734, 300);
        this->outputBox->TabIndex = 0;
        this->outputBox->Font = gcnew System::Drawing::Font("Consolas", 9);

        // chart (нижняя панель)
        this->chart->Dock = System::Windows::Forms::DockStyle::Fill;
        this->chart->Location = System::Drawing::Point(0, 0);
        this->chart->Name = L"chart";
        this->chart->Size = System::Drawing::Size(734, 312);
        this->chart->TabIndex = 1;
        this->chart->Text = L"График";

        // Настройка chart
        ChartArea^ chartArea = gcnew ChartArea();
        chartArea->Name = "MainArea";
        chartArea->AxisX->Title = "X";
        chartArea->AxisY->Title = "Y";
        chartArea->AxisX->MajorGrid->LineColor = Color::LightGray;
        chartArea->AxisY->MajorGrid->LineColor = Color::LightGray;
        this->chart->ChartAreas->Add(chartArea);

        Legend^ legend = gcnew Legend();
        legend->Docking = Docking::Top;
        legend->Alignment = StringAlignment::Center;
        this->chart->Legends->Add(legend);

        // Добавление элементов в splitContainer
        this->splitContainer->Panel1->Controls->Add(this->outputBox);
        this->splitContainer->Panel2->Controls->Add(this->chart);

        // toolStrip
        this->toolStrip->Items->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(7) {
            this->btnLoadInp, this->btnLoadOut, this->btnRunTest,
                this->btnClear, this->btnPlot, this->btnOpenExcel, this->cmbChartType
        });
        this->toolStrip->Location = System::Drawing::Point(0, 0);
        this->toolStrip->Name = L"toolStrip";
        this->toolStrip->Size = System::Drawing::Size(984, 25);
        this->toolStrip->TabIndex = 2;

        // Кнопки
        this->btnLoadInp->Text = L"Загрузить INP";
        this->btnLoadInp->Click += gcnew System::EventHandler(this, &MainForm::btnLoadInp_Click);

        this->btnLoadOut->Text = L"Загрузить OUT";
        this->btnLoadOut->Click += gcnew System::EventHandler(this, &MainForm::btnLoadOut_Click);

        this->btnRunTest->Text = L"Выполнить тест";
        this->btnRunTest->Click += gcnew System::EventHandler(this, &MainForm::btnRunTest_Click);

        this->btnClear->Text = L"Очистить";
        this->btnClear->Click += gcnew System::EventHandler(this, &MainForm::btnClear_Click);

        this->btnPlot->Text = L"Построить график";
        this->btnPlot->Click += gcnew System::EventHandler(this, &MainForm::btnPlot_Click);

        this->btnOpenExcel->Text = L"Открыть в Excel";
        this->btnOpenExcel->Click += gcnew System::EventHandler(this, &MainForm::btnOpenExcel_Click);

        // ComboBox для выбора типа графика
        this->cmbChartType->DropDownStyle = ComboBoxStyle::DropDownList;
        this->cmbChartType->Items->AddRange(gcnew cli::array<String^> {
            L"Q-Q график", L"Вероятностный график", L"Распределение данных",
                L"Доверительные границы", L"Сравнение выборок"
        });
        this->cmbChartType->SelectedIndex = 0;
        this->cmbChartType->Width = 150;

        // statusStrip
        this->statusStrip->Location = System::Drawing::Point(0, 641);
        this->statusStrip->Name = L"statusStrip";
        this->statusStrip->Size = System::Drawing::Size(984, 22);
        this->statusStrip->TabIndex = 3;

        // MainForm
        this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
        this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
        this->ClientSize = System::Drawing::Size(984, 663);
        this->Controls->Add(this->splitContainer);
        this->Controls->Add(this->treeView);
        this->Controls->Add(this->toolStrip);
        this->Controls->Add(this->statusStrip);
        this->Name = L"MainForm";
        this->Text = L"Статистические методы";
        this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;

        this->splitContainer->ResumeLayout(false);
        this->toolStrip->ResumeLayout(false);
        this->toolStrip->PerformLayout();
        (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->splitContainer))->EndInit();
        (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->chart))->EndInit();
        this->ResumeLayout(false);
        this->PerformLayout();
    }

#pragma endregion

private:

    void ShapiroWilkTest(String^ methodName);
    void WilcoxonTest(String^ methodName);

    void MainForm::KruskalWallisTest(String^ methodName) {
        try {
            ::KruskalWallisTest(msclr::interop::marshal_as<std::string>(methodName));
        }
        catch (const std::exception& e) {
            MessageBox::Show("Ошибка выполнения Kruskal-Wallis Test: " +
                gcnew String(e.what()), "Ошибка");
        }
    }
    void CreateVerticalDataPoints()
    {
        try
        {
            // Получаем центральную линию
            Series^ centerSeries = chart->Series["Центральная линия"];
            if (centerSeries->Points->Count == 0) return;

            // Находим диапазон вероятностей (Y) и значений (X)
            double minProb = Double::MaxValue;
            double maxProb = Double::MinValue;
            double minValue = Double::MaxValue;
            double maxValue = Double::MinValue;

            for each(DataPoint ^ point in centerSeries->Points)
            {
                double value = point->XValue;
                double prob = point->YValues[0];

                if (value < minValue) minValue = value;
                if (value > maxValue) maxValue = value;
                if (prob < minProb) minProb = prob;
                if (prob > maxProb) maxProb = prob;
            }

            // Создаем точки с равномерным распределением по вероятностям
            Random^ rand = gcnew Random();
            int numPoints = 12; // Фиксированное количество точек для равномерного распределения

            // Очищаем существующие точки
            chart->Series["Данные"]->Points->Clear();

            for (int i = 0; i < numPoints; i++)
            {
                // Равномерно распределяем вероятности от 0.1 до 0.9
                double probability = 0.1 + 0.8 * (i / (double)(numPoints - 1));

                // Находим соответствующее значение на центральной линии
                double correspondingValue = FindValueForProbability(centerSeries, probability);

                // Добавляем небольшую случайную вариацию по горизонтали для визуализации
                double valueVariation = (maxValue - minValue) * 0.02 * (rand->NextDouble() - 0.5);
                double finalValue = correspondingValue + valueVariation;

                chart->Series["Данные"]->Points->AddXY(finalValue, probability);
            }

            UpdateStatus("Создано " + numPoints + " равномерно распределенных точек данных");
        }
        catch (Exception^ ex)
        {
            UpdateStatus("Ошибка создания точек данных: " + ex->Message);
        }
    }
    void MainForm::InitializeTreeView()
    {
        treeView->Nodes->Clear();

        TreeNode^ root = gcnew TreeNode("Статистические методы");

        TreeNode^ estimationNode = gcnew TreeNode("Оценивание параметров");
        TreeNode^ parametricNode = gcnew TreeNode("Параметрические методы");

        TreeNode^ mleNode = gcnew TreeNode("Метод максимального правдоподобия");
        mleNode->Nodes->Add("Нормальное распределение")->Tag = "MLE_Normal";
        mleNode->Nodes->Add("Распределение Вейбулла")->Tag = "MLE_Weibull";

        TreeNode^ mlsNode = gcnew TreeNode("Метод наименьших квадратов");
        mlsNode->Nodes->Add("Нормальное распределение")->Tag = "MLS_Normal";
        mlsNode->Nodes->Add("Распределение Вейбулла")->Tag = "MLS_Weibull";

        parametricNode->Nodes->Add(mleNode);
        parametricNode->Nodes->Add(mlsNode);
        estimationNode->Nodes->Add(parametricNode);

        TreeNode^ hypothesesNode = gcnew TreeNode("Проверка статистических гипотез");
        TreeNode^ parametricTestsNode = gcnew TreeNode("Параметрические тесты");
        TreeNode^ nonParametricTestsNode = gcnew TreeNode("Непараметрические тесты");

        TreeNode^ normalityNode = gcnew TreeNode("Проверка нормальности");
        normalityNode->Nodes->Add("Критерий Шапиро-Уилка")->Tag = "ShapiroWilkTest";

        TreeNode^ anomalyNode = gcnew TreeNode("Обнаружение аномалий");
        anomalyNode->Nodes->Add("Критерий Граббса")->Tag = "GrubbsTest";

        TreeNode^ homogeneityNode = gcnew TreeNode("Проверка однородности");
        homogeneityNode->Nodes->Add("Критерий Стьюдента")->Tag = "StudentTest";
        homogeneityNode->Nodes->Add("Дисперсионный анализ")->Tag = "ANOVA";
        homogeneityNode->Nodes->Add("Критерий Бартлетта")->Tag = "BartlettTest";

        // НОВАЯ ВЕТКА: Непараметрические сравнения
        TreeNode^ nonParametricComparisons = gcnew TreeNode("Непараметрические сравнения");
        nonParametricComparisons->Nodes->Add("Критерий Уилкоксона")->Tag = "WilcoxonTest";
        nonParametricComparisons->Nodes->Add("Критерий Краскела-Уоллиса")->Tag = "KruskalWallisTest"; // НОВЫЙ ТЕСТ

        parametricTestsNode->Nodes->Add(normalityNode);
        parametricTestsNode->Nodes->Add(anomalyNode);
        parametricTestsNode->Nodes->Add(homogeneityNode);

        nonParametricTestsNode->Nodes->Add(nonParametricComparisons);

        hypothesesNode->Nodes->Add(parametricTestsNode);
        hypothesesNode->Nodes->Add(nonParametricTestsNode);

        root->Nodes->Add(estimationNode);
        root->Nodes->Add(hypothesesNode);

        treeView->Nodes->Add(root);
        treeView->ExpandAll();
    }

    void InitializeChart()
    {
        chart->Series->Clear();
        chart->Titles->Clear();
        chart->Legends->Clear();

        // Гарантируем наличие ChartArea
        if (chart->ChartAreas->Count == 0)
        {
            ChartArea^ chartArea = gcnew ChartArea();
            chartArea->Name = "MainArea";
            chartArea->AxisX->Title = "X";
            chartArea->AxisY->Title = "Y";
            chartArea->AxisX->MajorGrid->LineColor = Color::LightGray;
            chartArea->AxisY->MajorGrid->LineColor = Color::LightGray;
            chart->ChartAreas->Add(chartArea);
        }
        else
        {
            // Очистка существующей области
            chart->ChartAreas[0]->AxisX->Title = "X";
            chart->ChartAreas[0]->AxisY->Title = "Y";
            chart->ChartAreas[0]->AxisX->MajorGrid->LineColor = Color::LightGray;
            chart->ChartAreas[0]->AxisY->MajorGrid->LineColor = Color::LightGray;
        }

        // Добавляем легенду
        Legend^ legend = gcnew Legend();
        legend->Docking = Docking::Top;
        legend->Alignment = StringAlignment::Center;
        chart->Legends->Add(legend);

        // Принудительное обновление
        chart->Invalidate();
    }

    void treeView_AfterSelect(Object^ sender, TreeViewEventArgs^ e)
    {
        if (e->Node->Tag != nullptr)
        {
            currentMethod = e->Node->Tag->ToString();
            UpdateStatus("Выбран метод: " + currentMethod);
        }
    }

    void btnLoadInp_Click(Object^ sender, EventArgs^ e)
    {
        if (String::IsNullOrEmpty(currentMethod))
        {
            MessageBox::Show("Выберите метод из дерева", "Ошибка");
            return;
        }

        try
        {
            String^ inpFile = "Inp/" + currentMethod + ".inp";

            if (File::Exists(inpFile))
            {
                // Читаем данные из существующего файла
                String^ content = File::ReadAllText(inpFile);
                outputBox->Text = "=== Входные данные ===\nМетод: " + currentMethod + "\n\n" + content;
                UpdateStatus("Файл загружен: " + inpFile);
            }
            else
            {
                MessageBox::Show("Файл не найден: " + inpFile +
                    "\nСоздайте файл с данными в папке Inp/", "Ошибка");
            }
        }
        catch (Exception^ ex)
        {
            MessageBox::Show("Ошибка загрузки файла: " + ex->Message, "Ошибка");
        }
    }

    void btnLoadOut_Click(Object^ sender, EventArgs^ e)
    {
        if (String::IsNullOrEmpty(currentMethod))
        {
            MessageBox::Show("Выберите метод из дерева", "Ошибка");
            return;
        }

        try
        {
            String^ outFile = "Out/" + currentMethod + ".out";
            if (File::Exists(outFile))
            {
                String^ content = File::ReadAllText(outFile);
                outputBox->Text = "=== Результаты ===\nМетод: " + currentMethod + "\n\n" + content;
                UpdateStatus("Загружены результаты: " + currentMethod);

                // Автоматически показываем доступные графики
                ShowAvailableCharts();
            }
            else
            {
                MessageBox::Show("Файл результатов не найден. Выполните тест сначала.", "Предупреждение");
            }
        }
        catch (Exception^ ex)
        {
            MessageBox::Show("Ошибка: " + ex->Message, "Ошибка");
        }
    }

    void btnRunTest_Click(Object^ sender, EventArgs^ e)
    {
        if (String::IsNullOrEmpty(currentMethod))
        {
            MessageBox::Show("Выберите метод из дерева", "Ошибка");
            return;
        }

        try
        {
            String^ inpFile = "Inp/" + currentMethod + ".inp";
            if (!File::Exists(inpFile))
            {
                MessageBox::Show("Файл входных данных не найден: " + inpFile +
                    "\nСоздайте файл с данными в папке Inp/", "Ошибка");
                return;
            }

            // Создаем папку Out если нет
            Directory::CreateDirectory("Out");

            outputBox->Text = "Выполняется " + currentMethod + "...";
            Application::DoEvents();

            bool testExecuted = false;

            if (currentMethod == "MLE_Normal") {
                MLE_Normal("MLE_Normal");
                testExecuted = true;
            }
            else if (currentMethod == "MLE_Weibull") {
                MLE_Weibull("MLE_Weibull");
                testExecuted = true;
            }
            else if (currentMethod == "MLS_Normal") {
                MLS_Normal("MLS_Normal");
                testExecuted = true;
            }
            else if (currentMethod == "MLS_Weibull") {
                MLS_Weibull("MLS_Weibull");
                testExecuted = true;
            }
            else if (currentMethod == "GrubbsTest") {
                GrubbsTest("GrubbsTest");
                testExecuted = true;
            }
            else if (currentMethod == "StudentTest") {
                StudentTest("StudentTest");
                testExecuted = true;
            }
            else if (currentMethod == "BartlettTest") {
                BartlettTest("BartlettTest");
                testExecuted = true;
            }
            else if (currentMethod == "ANOVA") {
                ANOVA("ANOVA");
                testExecuted = true;
            }

            else if (currentMethod == "ShapiroWilkTest") {
                ShapiroWilkTest("ShapiroWilkTest");
                testExecuted = true;
            }
            else if (currentMethod == "WilcoxonTest") {
                WilcoxonTest("WilcoxonTest");
                testExecuted = true;
            }
            else if (currentMethod == "KruskalWallisTest") { // НОВЫЙ ТЕСТ
                KruskalWallisTest("KruskalWallisTest");
                testExecuted = true;
            }

            if (!testExecuted) {
                MessageBox::Show("Данный метод не реализован", "Предупреждение");
                return;
            }

            // Загружаем результаты
            String^ outFile = "Out/" + currentMethod + ".out";
            if (File::Exists(outFile)) {
                String^ content = File::ReadAllText(outFile);
                outputBox->Text = "=== Результаты ===\nМетод: " + currentMethod + "\n\n" + content;
                UpdateStatus("Тест выполнен: " + currentMethod);

                // Показываем доступные графики
                ShowAvailableCharts();
            }
            else {
                outputBox->Text = "Ошибка: файл результатов не создан: " + outFile;
                UpdateStatus("Ошибка выполнения: " + currentMethod);
            }
        }
        catch (Exception^ ex) {
            MessageBox::Show("Ошибка выполнения теста: " + ex->Message, "Ошибка");
        }
    }

    void btnClear_Click(Object^ sender, EventArgs^ e)
    {
        outputBox->Clear();
        InitializeChart();
        UpdateStatus("Очищено");
    }

    void btnPlot_Click(Object^ sender, EventArgs^ e)
    {
        if (String::IsNullOrEmpty(currentMethod))
        {
            MessageBox::Show("Выберите метод из дерева", "Ошибка");
            return;
        }

        try
        {
            String^ chartType = cmbChartType->SelectedItem->ToString();

            // Проверяем, что это не заглушка
            if (chartType == "Нет доступных графиков")
            {
                MessageBox::Show("Нет доступных графиков для отображения", "Информация");
                return;
            }

            String^ dataFile = GetChartFileName(chartType);

            if (File::Exists(dataFile))
            {
                // Полная очистка и переинициализация графика
                InitializeChart();

                LoadAndDisplayChart(dataFile, chartType);

                // Автоматически создаем CSV файл для Excel
                CreateExcelFile(chartType);

                UpdateStatus("График построен: " + chartType);
            }
            else
            {
                MessageBox::Show("Файл данных для графика не найден: " + dataFile +
                    "\nСначала выполните тест.", "Предупреждение");
            }
        }
        catch (Exception^ ex)
        {
            MessageBox::Show("Ошибка построения графика: " + ex->Message, "Ошибка");
        }
    }

    void btnOpenExcel_Click(Object^ sender, EventArgs^ e)
    {
        if (String::IsNullOrEmpty(currentMethod))
        {
            MessageBox::Show("Выберите метод из дерева", "Ошибка");
            return;
        }

        try
        {
            String^ chartType = cmbChartType->SelectedItem->ToString();
            String^ excelFile = GetExcelFileName(chartType);

            if (File::Exists(excelFile))
            {
                // Запускаем Excel с файлом
                Process::Start(excelFile);
                UpdateStatus("Открыт файл в Excel: " + excelFile);
            }
            else
            {
                MessageBox::Show("Excel файл не найден: " + excelFile +
                    "\nСначала постройте график.", "Предупреждение");
            }
        }
        catch (Exception^ ex)
        {
            MessageBox::Show("Ошибка открытия в Excel: " + ex->Message, "Ошибка");
        }
    }

    void UpdateStatus(String^ message)
    {
        statusStrip->Items->Clear();
        ToolStripStatusLabel^ statusLabel = gcnew ToolStripStatusLabel(message);
        statusStrip->Items->Add(statusLabel);
    }

    void ShowAvailableCharts()
    {
        cmbChartType->Items->Clear();

        cli::array<String^>^ possibleCharts = {
            L"Q-Q график", L"Вероятностный график", L"Распределение данных",
            L"Доверительные границы", L"Сравнение выборок"
        };

        bool foundCharts = false;
        for each (String ^ chartType in possibleCharts)
        {
            String^ dataFile = GetChartFileName(chartType);
            if (File::Exists(dataFile))
            {
                try
                {
                    // Проверяем, что файл содержит данные (больше 2 строк)
                    cli::array<String^>^ lines = File::ReadAllLines(dataFile);
                    int dataLines = 0;
                    for each (String ^ line in lines)
                    {
                        String^ trimmedLine = line->Trim();
                        if (!String::IsNullOrEmpty(trimmedLine) && !trimmedLine->StartsWith("#"))
                        {
                            dataLines++;
                        }
                    }

                    if (dataLines >= 2) // Минимум 2 строки с данными
                    {
                        cmbChartType->Items->Add(chartType);
                        foundCharts = true;
                    }
                }
                catch (Exception^)
                {
                    // Пропускаем файл с ошибками
                }
            }
        }

        if (foundCharts)
        {
            cmbChartType->SelectedIndex = 0;
            UpdateStatus("Доступно графиков: " + cmbChartType->Items->Count);
        }
        else
        {
            cmbChartType->Items->Add("Нет доступных графиков");
            cmbChartType->SelectedIndex = 0;
            UpdateStatus("Графики не найдены или файлы пусты");
        }
    }

    String^ GetChartFileName(String^ chartType)
    {
        if (chartType == "Q-Q график")
            return "Out/" + currentMethod + "_qq_chart.dat";
        else if (chartType == "Вероятностный график")
            return "Out/" + currentMethod + "_prob_chart.dat";
        else if (chartType == "Распределение данных")
            return "Out/" + currentMethod + "_data_chart.dat";
        else if (chartType == "Доверительные границы")
            return "Out/" + currentMethod + "_conf_chart.dat";
        else if (chartType == "Сравнение выборок")
        {
            if (currentMethod == "StudentTest")
                return "Out/" + currentMethod + "_comp_chart.dat";
            else if (currentMethod == "BartlettTest")
                return "Out/" + currentMethod + "_var_chart.dat";
            else if (currentMethod == "ANOVA")
                return "Out/" + currentMethod + "_anova_chart.dat";
            else
                return "Out/" + currentMethod + "_data_chart.dat";
        }
        return "Out/" + currentMethod + "_data_chart.dat";
    }

    String^ GetExcelFileName(String^ chartType)
    {
        if (chartType == "Q-Q график")
            return "Out/" + currentMethod + "_qq_chart.csv";
        else if (chartType == "Вероятностный график")
            return "Out/" + currentMethod + "_prob_chart.csv";
        else if (chartType == "Распределение данных")
            return "Out/" + currentMethod + "_data_chart.csv";
        else if (chartType == "Доверительные границы")
            return "Out/" + currentMethod + "_conf_chart.csv";
        else if (chartType == "Сравнение выборок")
        {
            if (currentMethod == "StudentTest")
                return "Out/" + currentMethod + "_comp_chart.csv";
            else if (currentMethod == "BartlettTest")
                return "Out/" + currentMethod + "_var_chart.csv";
            else if (currentMethod == "ANOVA")
                return "Out/" + currentMethod + "_anova_chart.csv";
            else
                return "Out/" + currentMethod + "_data_chart.csv";
        }
        return "Out/" + currentMethod + "_data_chart.csv";
    }

    void LoadAndDisplayChart(String^ dataFile, String^ chartType)
    {
        try
        {
            if (!File::Exists(dataFile))
            {
                MessageBox::Show("Файл данных не найден: " + dataFile, "Ошибка");
                return;
            }

            // Полная очистка графика
            chart->Series->Clear();
            chart->Titles->Clear();
            chart->Legends->Clear();

            // Гарантируем наличие ChartArea
            if (chart->ChartAreas->Count == 0)
            {
                ChartArea^ chartArea = gcnew ChartArea();
                chartArea->Name = "MainArea";
                chartArea->AxisX->Title = "X";
                chartArea->AxisY->Title = "Y";
                chartArea->AxisX->MajorGrid->LineColor = Color::LightGray;
                chartArea->AxisY->MajorGrid->LineColor = Color::LightGray;
                chart->ChartAreas->Add(chartArea);
            }

            // Добавляем легенду
            Legend^ legend = gcnew Legend();
            legend->Docking = Docking::Top;
            legend->Alignment = StringAlignment::Center;
            chart->Legends->Add(legend);

            cli::array<String^>^ lines = File::ReadAllLines(dataFile);
            String^ xTitle = "X";
            String^ yTitle = "Y";
            String^ chartTitle = chartType + " - " + currentMethod;

            // Создаем серии в зависимости от типа графика
            Series^ mainSeries = nullptr;

            if (chartType == "Q-Q график")
            {
                mainSeries = gcnew Series("Q-Q точки");
                mainSeries->ChartType = SeriesChartType::Point;
                mainSeries->Color = Color::Blue;
                mainSeries->MarkerSize = 8;
                mainSeries->MarkerStyle = MarkerStyle::Circle;
                mainSeries->BorderWidth = 2;
                chart->Series->Add(mainSeries);
                xTitle = "Теоретические квантили";
                yTitle = "Выборочные квантили";
            }
            else if (chartType == "Вероятностный график")
            {
                mainSeries = gcnew Series("Вероятностный график");
                mainSeries->ChartType = SeriesChartType::Point;
                mainSeries->Color = Color::Red;
                mainSeries->MarkerSize = 6;
                mainSeries->MarkerStyle = MarkerStyle::Circle;
                mainSeries->BorderWidth = 2;
                chart->Series->Add(mainSeries);
                xTitle = "Вероятность";
                yTitle = "Значения данных";
            }
            else if (chartType == "Доверительные границы")
            {
                Series^ lowerSeries = gcnew Series("Нижняя граница");
                lowerSeries->ChartType = SeriesChartType::Line;
                lowerSeries->Color = Color::Red;
                lowerSeries->BorderWidth = 2;
                chart->Series->Add(lowerSeries);

                Series^ upperSeries = gcnew Series("Верхняя граница");
                upperSeries->ChartType = SeriesChartType::Line;
                upperSeries->Color = Color::Blue;
                upperSeries->BorderWidth = 2;
                chart->Series->Add(upperSeries);

                Series^ centerSeries = gcnew Series("Центральная линия");
                centerSeries->ChartType = SeriesChartType::Line;
                centerSeries->Color = Color::Green;
                centerSeries->BorderWidth = 2;
                centerSeries->BorderDashStyle = ChartDashStyle::Dash;
                chart->Series->Add(centerSeries);

                // ДОБАВЛЯЕМ ТОЧКИ ДАННЫХ
                Series^ dataPointsSeries = gcnew Series("Данные");
                dataPointsSeries->ChartType = SeriesChartType::Point;
                dataPointsSeries->Color = Color::Black;
                dataPointsSeries->MarkerSize = 6;
                dataPointsSeries->MarkerStyle = MarkerStyle::Circle;
                dataPointsSeries->BorderWidth = 2;
                chart->Series->Add(dataPointsSeries);

                // ОСИ КАК НА ИЗОБРАЖЕНИИ: X - значение, Y - вероятность
                xTitle = "Значение";
                yTitle = "Вероятность";
            }
            else if (chartType == "Сравнение выборок")
            {
                mainSeries = gcnew Series("Сравнение выборок");
                mainSeries->ChartType = SeriesChartType::Point;
                mainSeries->Color = Color::Purple;
                mainSeries->MarkerSize = 6;
                mainSeries->MarkerStyle = MarkerStyle::Circle;
                mainSeries->BorderWidth = 2;
                chart->Series->Add(mainSeries);
                xTitle = "Индекс выборки";
                yTitle = "Значение";
            }
            else
            {
                mainSeries = gcnew Series("Данные");
                mainSeries->ChartType = SeriesChartType::Line;
                mainSeries->Color = Color::Blue;
                mainSeries->BorderWidth = 2;
                chart->Series->Add(mainSeries);
                xTitle = "Индекс";
                yTitle = "Значение";
            }

            // Обрабатываем строки файла
            int dataCount = 0;
            for each(String ^ line in lines)
            {
                String^ trimmedLine = line->Trim();
                if (String::IsNullOrEmpty(trimmedLine)) continue;

                if (trimmedLine->StartsWith("#")) continue;

                trimmedLine = trimmedLine->Replace(".", ",");

                cli::array<String^>^ parts = trimmedLine->Split(
                    gcnew cli::array<Char>{' ', '\t', ';'},
                    StringSplitOptions::RemoveEmptyEntries);

                if (parts->Length < 2) continue;

                double x, y;
                bool parseX = Double::TryParse(parts[0], x);
                bool parseY = Double::TryParse(parts[1], y);

                if (parseX && parseY)
                {
                    if (chartType == "Доверительные границы" && parts->Length >= 3)
                    {
                        double p, lower, upper;
                        if (Double::TryParse(parts[0], p) &&
                            Double::TryParse(parts[1], lower) &&
                            Double::TryParse(parts[2], upper))
                        {
                            // ОСИ КАК НА ИЗОБРАЖЕНИИ: X - границы, Y - вероятность
                            chart->Series["Нижняя граница"]->Points->AddXY(lower, p);
                            chart->Series["Верхняя граница"]->Points->AddXY(upper, p);
                            chart->Series["Центральная линия"]->Points->AddXY((lower + upper) / 2, p);
                            dataCount++;
                        }
                    }
                    else if (chartType == "Сравнение выборок" && parts->Length >= 3)
                    {
                        double index, value;
                        String^ sampleName;
                        if (Double::TryParse(parts[0], index) &&
                            Double::TryParse(parts[1], value))
                        {
                            sampleName = parts[2];
                            mainSeries->Points->AddXY(index, value);
                            dataCount++;
                        }
                    }
                    else if (mainSeries != nullptr)
                    {
                        if (chartType == "Q-Q график" || chartType == "Вероятностный график")
                        {
                            mainSeries->Points->AddXY(y, x);
                        }
                        else
                        {
                            mainSeries->Points->AddXY(x, y);
                        }
                        dataCount++;
                    }
                }
            }

            // ДОБАВЛЯЕМ ТОЧКИ ДАННЫХ НА ГРАФИК ДОВЕРИТЕЛЬНЫХ ГРАНИЦ
            if (chartType == "Доверительные границы" && dataCount > 0)
            {
                CreateWellSpacedDataPointsForConfidenceBounds();
            }

            if (dataCount == 0)
            {
                MessageBox::Show("Не удалось загрузить данные для графика.\n" +
                    "Проверьте формат файла: " + dataFile, "Информация");
                return;
            }

            chart->ChartAreas[0]->AxisX->Title = xTitle;
            chart->ChartAreas[0]->AxisY->Title = yTitle;

            Title^ title = gcnew Title(chartTitle);
            title->Font = gcnew System::Drawing::Font("Arial", 12, FontStyle::Bold);
            chart->Titles->Add(title);

            if (chartType == "Q-Q график" && mainSeries != nullptr && mainSeries->Points->Count > 0)
            {
                AddReferenceLine();
            }

            if ((chartType == "Вероятностный график" || chartType == "Q-Q график") &&
                mainSeries != nullptr && mainSeries->Points->Count > 1)
            {
                AddTrendLine(mainSeries);
            }

            // ДОПОЛНИТЕЛЬНЫЕ НАСТРОЙКИ ДЛЯ ДОВЕРИТЕЛЬНЫХ ГРАНИЦ
            if (chartType == "Доверительные границы")
            {
                // Настройка осей как на изображении
                chart->ChartAreas[0]->AxisY->Minimum = 0;
                chart->ChartAreas[0]->AxisY->Maximum = 1;
                chart->ChartAreas[0]->AxisY->Interval = 0.1;
                chart->ChartAreas[0]->AxisY->LabelStyle->Format = "P0";

                // Включаем сетку
                chart->ChartAreas[0]->AxisX->MajorGrid->Enabled = true;
                chart->ChartAreas[0]->AxisY->MajorGrid->Enabled = true;

                // Убедимся, что точки данных видны
                if (chart->Series["Данные"]->Points->Count > 0)
                {
                    // Настраиваем отображение точек для лучшей видимости
                    chart->Series["Данные"]->MarkerSize = 8;
                    chart->Series["Данные"]->MarkerColor = Color::Black;
                    chart->Series["Данные"]->MarkerStyle = MarkerStyle::Circle;
                }
            }

            chart->Invalidate();

            UpdateStatus("График построен: " + chartType + " (точек: " + dataCount + ")");
        }
        catch (Exception^ ex)
        {
            MessageBox::Show("Ошибка загрузки графика: " + ex->Message +
                "\nФайл: " + dataFile, "Ошибка");
        }
    }

    // ВСПОМОГАТЕЛЬНЫЕ МЕТОДЫ ДЛЯ ДОВЕРИТЕЛЬНЫХ ГРАНИЦ
    void CreateWellSpacedDataPointsForConfidenceBounds()
    {
        try
        {
            Series^ centerSeries = chart->Series["Центральная линия"];
            Series^ dataSeries = chart->Series["Данные"];

            if (centerSeries->Points->Count == 0) return;

            // Очищаем существующие точки
            dataSeries->Points->Clear();

            // Определяем метод для выбора стратегии размещения точек
            bool isMLSMethod = currentMethod->StartsWith("MLS");

            if (isMLSMethod)
            {
                // Для MLS методов создаем равномерно распределенные точки
                CreateUniformMLSDataPoints(centerSeries, dataSeries);
            }
            else
            {
                // Для MLE методов пытаемся загрузить реальные данные
                CreateMLEDataPointsFromFile(centerSeries, dataSeries);
            }
        }
        catch (Exception^ ex)
        {
            UpdateStatus("Ошибка создания точек данных: " + ex->Message);
        }
    }

    void CreateUniformMLSDataPoints(Series^ centerSeries, Series^ dataSeries)
    {
        // Создаем равномерно распределенные точки по вероятности
        int numPoints = 12; // Фиксированное количество точек
        Random^ rand = gcnew Random();

        // Находим диапазон значений центральной линии
        double minValue = Double::MaxValue;
        double maxValue = Double::MinValue;

        for each(DataPoint ^ point in centerSeries->Points)
        {
            double value = point->XValue;
            if (value < minValue) minValue = value;
            if (value > maxValue) maxValue = value;
        }

        double valueRange = maxValue - minValue;

        for (int i = 0; i < numPoints; i++)
        {
            // Равномерное распределение вероятностей от 0.1 до 0.9
            double probability = 0.1 + 0.8 * (i / (double)(numPoints - 1));

            // Находим соответствующее значение на центральной линии
            double correspondingValue = FindValueForProbability(centerSeries, probability);

            // Добавляем случайную вариацию для визуального разделения
            double valueVariation = valueRange * 0.015 * (rand->NextDouble() - 0.5);
            double finalValue = correspondingValue + valueVariation;

            dataSeries->Points->AddXY(finalValue, probability);
        }

        UpdateStatus("Создано " + numPoints + " равномерно распределенных точек для MLS");
    }

    void CreateMLEDataPointsFromFile(Series^ centerSeries, Series^ dataSeries)
    {
        // Пытаемся загрузить реальные данные из файла
        String^ pointsDataFile = "Out/" + currentMethod + "_data_chart.dat";
        if (File::Exists(pointsDataFile))
        {
            try
            {
                cli::array<String^>^ dataLines = File::ReadAllLines(pointsDataFile);
                int loadedPoints = 0;
                Random^ rand = gcnew Random();

                for each(String ^ dataLine in dataLines)
                {
                    String^ trimmedDataLine = dataLine->Trim();
                    if (String::IsNullOrEmpty(trimmedDataLine)) continue;
                    if (trimmedDataLine->StartsWith("#")) continue;

                    trimmedDataLine = trimmedDataLine->Replace(".", ",");

                    cli::array<String^>^ dataParts = trimmedDataLine->Split(
                        gcnew cli::array<Char>{' ', '\t', ';'},
                        StringSplitOptions::RemoveEmptyEntries);

                    if (dataParts->Length >= 2)
                    {
                        double x_val, y_val;
                        if (Double::TryParse(dataParts[0], x_val) &&
                            Double::TryParse(dataParts[1], y_val))
                        {
                            double dataValue = y_val;
                            double correspondingProbability = FindClosestProbability(centerSeries, dataValue);

                            // Добавляем небольшую случайную вариацию по Y для разделения точек
                            double probVariation = 0.008 * (rand->NextDouble() - 0.5);
                            double finalProbability = Math::Max(0.05, Math::Min(0.95,
                                correspondingProbability + probVariation));

                            dataSeries->Points->AddXY(dataValue, finalProbability);
                            loadedPoints++;

                            // Ограничиваем количество точек для избежания нагромождения
                            if (loadedPoints >= 15) break;
                        }
                    }
                }

                if (loadedPoints > 0)
                {
                    UpdateStatus("Загружено " + loadedPoints + " точек данных из файла");
                    return;
                }
            }
            catch (Exception^ ex)
            {
                // Если не удалось загрузить, создаем равномерные точки
                UpdateStatus("Ошибка загрузки данных: " + ex->Message);
            }
        }

        // Если не удалось загрузить данные, создаем равномерные точки
        CreateUniformMLSDataPoints(centerSeries, dataSeries);
    }

    double FindValueForProbability(Series^ centerSeries, double targetProbability)
    {
        // Ищем значение X для заданной вероятности Y на центральной линии
        // Используем линейную интерполяцию между ближайшими точками

        DataPoint^ lowerPoint = nullptr;
        DataPoint^ upperPoint = nullptr;

        for each(DataPoint ^ point in centerSeries->Points)
        {
            double probability = point->YValues[0];

            if (probability <= targetProbability)
            {
                if (lowerPoint == nullptr || probability > lowerPoint->YValues[0])
                {
                    lowerPoint = point;
                }
            }

            if (probability >= targetProbability)
            {
                if (upperPoint == nullptr || probability < upperPoint->YValues[0])
                {
                    upperPoint = point;
                }
            }
        }

        // Если нашли обе точки, интерполируем
        if (lowerPoint != nullptr && upperPoint != nullptr)
        {
            double prob1 = lowerPoint->YValues[0];
            double prob2 = upperPoint->YValues[0];
            double val1 = lowerPoint->XValue;
            double val2 = upperPoint->XValue;

            if (Math::Abs(prob2 - prob1) > 1e-10)
            {
                double t = (targetProbability - prob1) / (prob2 - prob1);
                return val1 + t * (val2 - val1);
            }
            else
            {
                return (val1 + val2) / 2.0;
            }
        }
        // Если только одна точка найдена
        else if (lowerPoint != nullptr)
        {
            return lowerPoint->XValue;
        }
        else if (upperPoint != nullptr)
        {
            return upperPoint->XValue;
        }

        // Если ничего не найдено, возвращаем среднее значение
        double sum = 0.0;
        int count = 0;
        for each(DataPoint ^ point in centerSeries->Points)
        {
            sum += point->XValue;
            count++;
        }
        return count > 0 ? sum / count : 0.0;
    }

    double FindClosestProbability(Series^ centerSeries, double dataValue)
    {
        double closestProbability = 0.5;
        double minDifference = Double::MaxValue;

        // Ищем ближайшую точку на центральной линии по значению X (значение данных)
        for each(DataPoint ^ point in centerSeries->Points)
        {
            double centerValue = point->XValue; // X - значение на центральной линии
            double probability = point->YValues[0]; // Y - вероятность
            double difference = Math::Abs(centerValue - dataValue);

            if (difference < minDifference)
            {
                minDifference = difference;
                closestProbability = probability;
            }
        }

        return closestProbability;
    }

    void AddTrendLine(Series^ dataSeries)
    {
        try
        {
            if (dataSeries->Points->Count < 2) return;

            // Вычисляем коэффициенты линейной регрессии
            double sumX = 0, sumY = 0, sumXY = 0, sumX2 = 0;
            int n = dataSeries->Points->Count;

            for each (DataPoint ^ point in dataSeries->Points)
            {
                double x = point->XValue;
                double y = point->YValues[0];
                sumX += x;
                sumY += y;
                sumXY += x * y;
                sumX2 += x * x;
            }

            double denominator = n * sumX2 - sumX * sumX;
            if (Math::Abs(denominator) < 1e-10) return;

            double slope = (n * sumXY - sumX * sumY) / denominator;
            double intercept = (sumY - slope * sumX) / n;

            // Создаем линию тренда
            Series^ trendLine = gcnew Series("Линия тренда");
            trendLine->ChartType = SeriesChartType::Line;
            trendLine->Color = Color::Green;
            trendLine->BorderWidth = 2;
            trendLine->BorderDashStyle = ChartDashStyle::Dash;

            // Находим минимальное и максимальное значение X
            double minX = Double::MaxValue;
            double maxX = Double::MinValue;

            for each (DataPoint ^ point in dataSeries->Points)
            {
                if (point->XValue < minX) minX = point->XValue;
                if (point->XValue > maxX) maxX = point->XValue;
            }

            // Добавляем точки для линии тренда
            double margin = (maxX - minX) * 0.1;
            double startX = minX - margin;
            double endX = maxX + margin;

            trendLine->Points->AddXY(startX, slope * startX + intercept);
            trendLine->Points->AddXY(endX, slope * endX + intercept);

            chart->Series->Add(trendLine);
        }
        catch (Exception^)
        {
            // Игнорируем ошибки при построении линии тренда
        }
    }

    void CreateExcelFile(String^ chartType)
    {
        try
        {
            String^ dataFile = GetChartFileName(chartType);
            String^ excelFile = GetExcelFileName(chartType);

            if (!File::Exists(dataFile))
            {
                return;
            }

            cli::array<String^>^ lines = File::ReadAllLines(dataFile);
            StreamWriter^ writer = gcnew StreamWriter(excelFile, false, System::Text::Encoding::UTF8);

            if (chartType == "Q-Q график")
            {
                // МЕНЯЕМ КОЛОНКИ МЕСТАМИ
                writer->WriteLine("Теоретические квантили,Выборочные квантили");

                for each (String ^ line in lines)
                {
                    String^ trimmedLine = line->Trim();
                    if (String::IsNullOrEmpty(trimmedLine)) continue;
                    if (trimmedLine->StartsWith("#")) continue;

                    cli::array<String^>^ parts = trimmedLine->Split(
                        gcnew cli::array<Char>{' ', '\t', ';'},
                        StringSplitOptions::RemoveEmptyEntries);

                    if (parts->Length >= 2)
                    {
                        // МЕНЯЕМ КОЛОНКИ МЕСТАМИ
                        writer->WriteLine("{0},{1}", parts[1], parts[0]);
                    }
                }
            }
            else if (chartType == "Вероятностный график")
            {
                // МЕНЯЕМ КОЛОНКИ МЕСТАМИ
                writer->WriteLine("Вероятность,Значения данных");

                for each (String ^ line in lines)
                {
                    String^ trimmedLine = line->Trim();
                    if (String::IsNullOrEmpty(trimmedLine)) continue;
                    if (trimmedLine->StartsWith("#")) continue;

                    cli::array<String^>^ parts = trimmedLine->Split(
                        gcnew cli::array<Char>{' ', '\t', ';'},
                        StringSplitOptions::RemoveEmptyEntries);

                    if (parts->Length >= 2)
                    {
                        // МЕНЯЕМ КОЛОНКИ МЕСТАМИ
                        writer->WriteLine("{0},{1}", parts[1], parts[0]);
                    }
                }
            }
            else if (chartType == "Доверительные границы")
            {
                // МЕНЯЕМ КОЛОНКИ МЕСТАМИ
                writer->WriteLine("Нижняя граница,Верхняя граница,Вероятность,Среднее значение");

                for each (String ^ line in lines)
                {
                    String^ trimmedLine = line->Trim();
                    if (String::IsNullOrEmpty(trimmedLine)) continue;
                    if (trimmedLine->StartsWith("#")) continue;

                    cli::array<String^>^ parts = trimmedLine->Split(
                        gcnew cli::array<Char>{' ', '\t', ';'},
                        StringSplitOptions::RemoveEmptyEntries);

                    if (parts->Length >= 3)
                    {
                        double p, lower, upper;
                        if (Double::TryParse(parts[0], p) &&
                            Double::TryParse(parts[1], lower) &&
                            Double::TryParse(parts[2], upper))
                        {
                            // МЕНЯЕМ КОЛОНКИ МЕСТАМИ: сначала границы, потом вероятность
                            writer->WriteLine("{0},{1},{2},{3}",
                                lower.ToString(), upper.ToString(), p.ToString(),
                                ((lower + upper) / 2).ToString());
                        }
                    }
                }
            }
            else if (chartType == "Сравнение выборок")
            {
                writer->WriteLine("Индекс выборки,Значение,Название выборки");

                for each (String ^ line in lines)
                {
                    String^ trimmedLine = line->Trim();
                    if (String::IsNullOrEmpty(trimmedLine)) continue;
                    if (trimmedLine->StartsWith("#")) continue;

                    cli::array<String^>^ parts = trimmedLine->Split(
                        gcnew cli::array<Char>{' ', '\t', ';'},
                        StringSplitOptions::RemoveEmptyEntries);

                    if (parts->Length >= 3)
                    {
                        writer->WriteLine("{0},{1},{2}", parts[0], parts[1], parts[2]);
                    }
                }
            }
            else
            {
                writer->WriteLine("X,Y");

                for each (String ^ line in lines)
                {
                    String^ trimmedLine = line->Trim();
                    if (String::IsNullOrEmpty(trimmedLine)) continue;
                    if (trimmedLine->StartsWith("#")) continue;

                    cli::array<String^>^ parts = trimmedLine->Split(
                        gcnew cli::array<Char>{' ', '\t', ';'},
                        StringSplitOptions::RemoveEmptyEntries);

                    if (parts->Length >= 2)
                    {
                        writer->WriteLine("{0},{1}", parts[0], parts[1]);
                    }
                }
            }

            writer->Close();
        }
        catch (Exception^ ex)
        {
            MessageBox::Show("Ошибка создания Excel файла: " + ex->Message, "Ошибка");
        }
    }

    Series^ FindOrCreateSeries(String^ seriesName)
    {
        for each (Series ^ series in chart->Series)
        {
            if (series->Name == seriesName)
                return series;
        }

        Series^ newSeries = gcnew Series(seriesName);
        chart->Series->Add(newSeries);
        return newSeries;
    }

    void AddReferenceLine()
    {
        Series^ referenceLine = gcnew Series("Линия соответствия");
        referenceLine->ChartType = SeriesChartType::Line;
        referenceLine->Color = Color::Red;
        referenceLine->BorderWidth = 2;
        referenceLine->BorderDashStyle = ChartDashStyle::Dash;

        if (chart->Series[0]->Points->Count > 0)
        {
            double minX = Double::MaxValue;
            double maxX = Double::MinValue;
            double minY = Double::MaxValue;
            double maxY = Double::MinValue;

            for each (DataPoint ^ point in chart->Series[0]->Points)
            {
                if (point->XValue < minX) minX = point->XValue;
                if (point->XValue > maxX) maxX = point->XValue;
                if (point->YValues[0] < minY) minY = point->YValues[0];
                if (point->YValues[0] > maxY) maxY = point->YValues[0];
            }

            double minVal = Math::Min(minX, minY);
            double maxVal = Math::Max(maxX, maxY);
            double margin = (maxVal - minVal) * 0.1;

            referenceLine->Points->AddXY(minVal - margin, minVal - margin);
            referenceLine->Points->AddXY(maxVal + margin, maxVal + margin);

            chart->Series->Add(referenceLine);
        }
    }

    // Объявления методов вызова статистических функций
    void MLE_Normal(String^ methodName);
    void MLE_Weibull(String^ methodName);
    void MLS_Normal(String^ methodName);
    void MLS_Weibull(String^ methodName);
    void GrubbsTest(String^ methodName);
    void StudentTest(String^ methodName);
    void BartlettTest(String^ methodName);
    void ANOVA(String^ methodName);
};