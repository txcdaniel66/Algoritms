#include "MainForm.h"

void MainForm::MLE_Normal(String^ methodName) {
    try {
        ::MLE_Normal(msclr::interop::marshal_as<std::string>(methodName));
    }
    catch (const std::exception& e) {
        MessageBox::Show("Ошибка выполнения MLE Normal: " +
            gcnew String(e.what()), "Ошибка");
    }
}

void MainForm::MLE_Weibull(String^ methodName) {
    try {
        ::MLE_Weibull(msclr::interop::marshal_as<std::string>(methodName));
    }
    catch (const std::exception& e) {
        MessageBox::Show("Ошибка выполнения MLE Weibull: " +
            gcnew String(e.what()), "Ошибка");
    }
}

void MainForm::MLS_Normal(String^ methodName) {
    try {
        ::MLS_Normal(msclr::interop::marshal_as<std::string>(methodName));
    }
    catch (const std::exception& e) {
        MessageBox::Show("Ошибка выполнения MLS Normal: " +
            gcnew String(e.what()), "Ошибка");
    }
}

void MainForm::MLS_Weibull(String^ methodName) {
    try {
        ::MLS_Weibull(msclr::interop::marshal_as<std::string>(methodName));
    }
    catch (const std::exception& e) {
        MessageBox::Show("Ошибка выполнения MLS Weibull: " +
            gcnew String(e.what()), "Ошибка");
    }
}

void MainForm::GrubbsTest(String^ methodName) {
    try {
        ::GrubbsTest(msclr::interop::marshal_as<std::string>(methodName));
    }
    catch (const std::exception& e) {
        MessageBox::Show("Ошибка выполнения Grubbs Test: " +
            gcnew String(e.what()), "Ошибка");
    }
}

void MainForm::StudentTest(String^ methodName) {
    try {
        ::StudentTest(msclr::interop::marshal_as<std::string>(methodName));
    }
    catch (const std::exception& e) {
        MessageBox::Show("Ошибка выполнения Student Test: " +
            gcnew String(e.what()), "Ошибка");
    }
}

void MainForm::BartlettTest(String^ methodName) {
    try {
        ::BartlettTest(msclr::interop::marshal_as<std::string>(methodName));
    }
    catch (const std::exception& e) {
        MessageBox::Show("Ошибка выполнения Bartlett Test: " +
            gcnew String(e.what()), "Ошибка");
    }
}

void MainForm::ANOVA(String^ methodName) {
    try {
        ::ANOVA(msclr::interop::marshal_as<std::string>(methodName));
    }
    catch (const std::exception& e) {
        MessageBox::Show("Ошибка выполнения ANOVA: " +
            gcnew String(e.what()), "Ошибка");
    }
}

void MainForm::ShapiroWilkTest(String^ methodName) {
    try {
        ::ShapiroWilkTest(msclr::interop::marshal_as<std::string>(methodName));
    }
    catch (const std::exception& e) {
        MessageBox::Show("Ошибка выполнения Shapiro-Wilk Test: " +
            gcnew String(e.what()), "Ошибка");
    }
}

void MainForm::WilcoxonTest(String^ methodName) {
    try {
        ::WilcoxonTest(msclr::interop::marshal_as<std::string>(methodName));
    }
    catch (const std::exception& e) {
        MessageBox::Show("Ошибка выполнения Wilcoxon Test: " +
            gcnew String(e.what()), "Ошибка");
    }
}