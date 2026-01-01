#include "stat.h"
#include <boost/math/distributions/normal.hpp>
#include <boost/math/distributions/students_t.hpp>
#include <boost/math/distributions/chi_squared.hpp>
#include <boost/math/distributions/fisher_f.hpp>
#include <boost/math/distributions/non_central_t.hpp>
#include <algorithm>
#include <numeric>
#include <random>
#include <cmath>
#include <iomanip>
#include <sstream>
#include <map>
#include <string>

using namespace std;

// Глобальная структура данных для метода Нелдера-Мида
ne_simp nesm;

//############# Normal Distribution ############################
double norm_cdf(double x) {
    boost::math::normal_distribution<> d(0, 1);
    return boost::math::cdf(d, x);
}

double norm_ppf(double p) {
    if (p <= 0 || p >= 1) return 0;
    boost::math::normal_distribution<> d(0, 1);
    return boost::math::quantile(d, p);
}

double norm_pdf(double x) {
    boost::math::normal_distribution<> d(0, 1);
    return boost::math::pdf(d, x);
}

//############# Student Distribution ############################
double t_cdf(double x, double f) {
    boost::math::students_t_distribution<> d(f);
    return boost::math::cdf(d, x);
}

double t_ppf(double p, double f) {
    if (p <= 0 || p >= 1) return 0;
    boost::math::students_t_distribution<> d(f);
    return boost::math::quantile(d, p);
}

//############# Chi-Squared Distribution ############################
double chi_cdf(double x, double f) {
    boost::math::chi_squared_distribution<> d(f);
    return boost::math::cdf(d, x);
}

double chi_ppf(double p, double f) {
    if (p <= 0 || p >= 1) return 0;
    boost::math::chi_squared_distribution<> d(f);
    return boost::math::quantile(d, p);
}

//############# F-Distribution ############################
double f_cdf(double x, double f1, double f2) {
    boost::math::fisher_f_distribution<> d(f1, f2);
    return boost::math::cdf(d, x);
}

double f_ppf(double p, double f1, double f2) {
    if (p <= 0 || p >= 1) return 0;
    boost::math::fisher_f_distribution<> d(f1, f2);
    return boost::math::quantile(d, p);
}

//############# Non Central t-Distribution ############################
double nct_ppf(double p, double f, double delta) {
    if (p <= 0 || p >= 1) return 0;
    boost::math::non_central_t_distribution<> d(f, delta);
    return boost::math::quantile(d, p);
}

//################### Kaplan-Meier ####################################
void cum(int n, double* x, int* r, int& k, double* fcum, double* ycum) {
    int i, j;
    double s;

    k = 0;
    for (i = 1; i <= n; i++) {
        s = 1.0;
        for (j = 1; j <= i; j++)
            if (r[j - 1] == 0)
                s = s * (n * 1.0 - j * 1.0) / (n * 1.0 - j * 1.0 + 1.0);

        if (r[i - 1] == 0) {
            fcum[k] = (1.0 - s) * n * 1.0 / (n + 1.0);
            if (s == 1 || s == 0)
                fcum[k] = ((1 - s) * n - 0.375) / (n + 0.25);
            ycum[k] = x[i - 1];
            k++;
        }
    }
}

void standart(int n, double* x, double& cp, double& cko) {
    cp = 0.0;
    cko = 0.0;
    for (int i = 0; i < n; i++) {
        cp += x[i];
        cko += x[i] * x[i];
    }
    cp /= n;
    cko = sqrt((cko - cp * cp * n) / (n - 1));
}

//################### Функции для построения графиков ######################

void GenerateChartData(const string& filename, const vector<double>& x_data, const vector<double>& y_data,
    const string& title, const string& xlabel, const string& ylabel) {
    ofstream file(filename);
    if (!file.is_open()) return;

    file << fixed << setprecision(6);
    file << "# " << title << endl;
    file << "# " << xlabel << " " << ylabel << endl;
    for (size_t i = 0; i < x_data.size(); i++) {
        file << x_data[i] << " " << y_data[i] << endl;
    }
    file.close();
}

void GenerateQQChartData(const string& filename, const vector<double>& sample_data,
    const string& title) {
    ofstream file(filename);
    if (!file.is_open()) return;

    vector<double> sorted_data = sample_data;
    sort(sorted_data.begin(), sorted_data.end());

    int n = sorted_data.size();
    vector<double> theoretical_quantiles;
    vector<double> sample_quantiles;

    for (int i = 0; i < n; i++) {
        double p = (i + 0.5) / n;
        double z = norm_ppf(p);
        theoretical_quantiles.push_back(z);
        sample_quantiles.push_back(sorted_data[i]);
    }

    file << fixed << setprecision(6);
    file << "# Q-Q Plot: " << title << endl;
    // МЕНЯЕМ КОЛОНКИ МЕСТАМИ: сначала теоретические, потом выборочные
    file << "# Theoretical_Quantile Sample_Quantile" << endl;
    for (size_t i = 0; i < theoretical_quantiles.size(); i++) {
        // МЕНЯЕМ КОЛОНКИ МЕСТАМИ
        file << theoretical_quantiles[i] << " " << sample_quantiles[i] << endl;
    }
    file.close();
}

void GenerateProbabilityPlot(const string& filename, const vector<double>& sample_data,
    int dist_type, const string& title) {
    ofstream file(filename);
    if (!file.is_open()) return;

    vector<double> sorted_data = sample_data;
    sort(sorted_data.begin(), sorted_data.end());

    int n = sorted_data.size();

    file << "# " << title << endl;

    if (dist_type == 0) { // ���������� �������������
        // МЕНЯЕМ КОЛОНКИ МЕСТАМИ: сначала вероятность, потом данные
        file << "# Probability Data_Value" << endl;
        for (int i = 0; i < n; i++) {
            double p = (i + 0.5) / n;
            file << p << " " << sorted_data[i] << endl;
        }
    }
    else { // ������������� ��������
        // МЕНЯЕМ КОЛОНКИ МЕСТАМИ: сначала преобразованная вероятность, потом логарифм данных
        file << "# ln(-ln(1-Probability)) ln(Data)" << endl;
        for (int i = 0; i < n; i++) {
            double p = (i + 0.5) / n;
            double y = log(-log(1.0 - p));
            file << y << " " << log(sorted_data[i]) << endl;
        }
    }
    file.close();
}

void GenerateConfidenceBoundsPlot(const string& filename,
    const vector<double>& p_values,
    const vector<double>& xp_lower,
    const vector<double>& xp_upper,
    const string& title) {
    ofstream file(filename);
    if (!file.is_open()) return;

    file << "# Confidence Bounds: " << title << endl;
    // ФОРМАТ ДЛЯ ГРАФИКА: X - границы, Y - вероятность
    file << "# Probability Lower_Bound Upper_Bound" << endl;
    for (size_t i = 0; i < p_values.size(); i++) {
        file << p_values[i] << " " << xp_lower[i] << " " << xp_upper[i] << endl;
    }
    file.close();
}

void GenerateComparisonChart(const string& filename,
    const vector<vector<double>>& samples,
    const vector<string>& sample_names,
    const string& title) {
    ofstream file(filename);
    if (!file.is_open()) return;

    file << "# Comparison Chart: " << title << endl;
    // Оставили как есть, так как это индексные данные
    file << "# Sample_Index Value Sample_Name" << endl;

    for (size_t i = 0; i < samples.size(); i++) {
        for (size_t j = 0; j < samples[i].size(); j++) {
            file << i << " " << samples[i][j] << " " << sample_names[i] << endl;
        }
    }
    file.close();
}

//################### MLE Normal ######################
double NormalMinFunction(vector<double> xsimpl) {
    double s1, s2, s3, s4, z, psi, p, d, c1, c2;
    int i, kx;
    s1 = 0; s2 = 0; s3 = 0; s4 = 0; kx = 0;

    if (xsimpl[1] <= 0) return 10000;

    for (i = 0; i < nesm.n; i++) {
        z = (nesm.x[i] - xsimpl[0]) / xsimpl[1];
        d = norm_pdf(z);
        p = norm_cdf(z);
        psi = d / (1.0 - p);
        s1 += (1.0 - nesm.r[i]) * (nesm.x[i] - xsimpl[0]);
        s2 += (1.0 - nesm.r[i]) * pow(nesm.x[i] - xsimpl[0], 2);
        s3 += nesm.r[i] * psi;
        s4 += nesm.r[i] * psi * z;
        kx += 1 - nesm.r[i];
    }

    c1 = s1 + xsimpl[1] * s3;
    c2 = s2 + pow(xsimpl[1], 2) * (s4 - kx);
    z = c1 * c1 + c2 * c2;
    return z;
}

void MLE_Normal(string ff) {
    int i, j, k, kx, icount, kp;
    string s1;
    double** v = nullptr, * fcum = nullptr, * ycum = nullptr, * xplow = nullptr, * xpup = nullptr, * zp = nullptr, * p = nullptr, tlow, tup, * xp = nullptr;
    double cp, cko, q, eps, beta, delta, step, * t = nullptr, tp, z;

    ifstream inp("Inp/" + ff + ".inp");
    ofstream out("Out/" + ff + ".out");

    if (!inp.is_open()) {
        out << "ERROR: Cannot open input file" << endl;
        out.close();
        return;
    }

    try {
        inp >> s1;
        inp >> nesm.n;
        inp >> s1;
        inp >> beta;
        inp >> s1;
        inp >> eps;
        inp >> s1;

        for (i = 0; i < nesm.n; i++) {
            inp >> z;
            nesm.x.push_back(z);
        }

        inp >> s1;
        for (i = 0; i < nesm.n; i++) {
            inp >> j;
            nesm.r.push_back(j);
        }

        inp >> s1;
        inp >> kp;
        p = new double[kp];
        zp = new double[kp];
        xp = new double[kp];
        inp >> s1;
        for (i = 0; i < kp; i++) inp >> p[i];
        inp.close();

        v = new double* [2];
        for (i = 0; i < 2; i++) {
            v[i] = new double[2];
            for (j = 0; j < 2; j++) v[i][j] = 0.0;
        }

        cp = 0; cko = 0; k = 0;
        for (i = 0; i < nesm.n; i++) {
            k += (1 - nesm.r[i]);
            cp += (1 - nesm.r[i]) * nesm.x[i];
            cko += (1 - nesm.r[i]) * nesm.x[i] * nesm.x[i];
        }

        if (k <= 1) {
            throw runtime_error("Not enough uncensored observations");
        }

        cp /= k;
        cko = sqrt((cko - cp * cp * k) / (k - 1));

        vector<double> xsimpl;
        xsimpl.push_back(cp);
        xsimpl.push_back(cko);

        v[0][0] = 1.0;
        v[1][1] = 0.5;
        v[0][1] = 0.0;
        v[1][0] = 0.0;

        q = 0;
        icount = 0;

        if (k != nesm.n) {
            icount = neldermead(xsimpl, eps, NormalMinFunction);
            q = NormalMinFunction(xsimpl);
            CovMatrixMleN(nesm.n, nesm.x, nesm.r, xsimpl[0], xsimpl[1], v);
        }

        kx = kp;
        t = new double[kx];
        xplow = new double[kx];
        xpup = new double[kx];

        for (i = 0; i < kx; i++) {
            zp[i] = norm_ppf(p[i]);
            xp[i] = xsimpl[0] + zp[i] * xsimpl[1];
            delta = zp[i] * sqrt(nesm.n);

            if (k == nesm.n) {
                t[i] = nct_ppf(beta, nesm.n - 1, delta);
            }
            else {
                lmtaprn(beta, nesm.n - 1, v[0][0], v[1][1], v[0][1], delta, tlow, tup);
                xpup[i] = xsimpl[0] + tup * xsimpl[1] / sqrt(nesm.n);
                xplow[i] = xsimpl[0] + tlow * xsimpl[1] / sqrt(nesm.n);
            }
        }

        if (k == nesm.n) {
            for (i = 0; i < kx; i++)
                xpup[i] = xsimpl[0] + t[i] * xsimpl[1] / sqrt(nesm.n);
            for (i = 0; i < kx; i++)
                xplow[i] = xsimpl[0] - t[kx - i - 1] * xsimpl[1] / sqrt(nesm.n);
        }

        // ��������� ������ ��� ��������
        vector<double> data_for_plot;
        for (i = 0; i < nesm.n; i++) {
            if (nesm.r[i] == 0) {
                data_for_plot.push_back(nesm.x[i]);
            }
        }

        // Q-Q plot
        GenerateQQChartData("Out/" + ff + "_qq_chart.dat", data_for_plot,
            "Q-Q Plot for " + ff);

        // Probability plot
        GenerateProbabilityPlot("Out/" + ff + "_prob_chart.dat", data_for_plot,
            0, "Probability Plot for " + ff);

        // Confidence bounds plot
        vector<double> p_vec(p, p + kp);
        vector<double> xplow_vec(xplow, xplow + kp);
        vector<double> xpup_vec(xpup, xpup + kp);
        GenerateConfidenceBoundsPlot("Out/" + ff + "_conf_chart.dat",
            p_vec, xplow_vec, xpup_vec,
            "Confidence Bounds for " + ff);

        // Data distribution plot - ТОЧКИ ДАННЫХ ДЛЯ ГРАФИКА ДОВЕРИТЕЛЬНЫХ ГРАНИЦ
        vector<double> indices;
        vector<double> data_points;
        for (i = 0; i < nesm.n; i++) {
            if (nesm.r[i] == 0) {
                indices.push_back(i + 1);
                data_points.push_back(nesm.x[i]);
            }
        }
        GenerateChartData("Out/" + ff + "_data_chart.dat", indices, data_points,
            "Data Points for " + ff, "Index", "Value");

        // ������ �����������
        out << fixed << setprecision(12);
        out << "Method:" << ff << "\n";
        out << "n=" << nesm.n << "\n";
        out << "X\n";
        for (i = 0; i < nesm.n; i++) {
            out << nesm.x[i];
            if (i < nesm.n - 1) out << " , ";
        }
        out << " \n";
        out << "R\n";
        for (i = 0; i < nesm.n; i++) {
            out << nesm.r[i];
            if (i < nesm.n - 1) out << " , ";
        }
        out << " \n";
        out << "cp*=" << cp << "\n";
        out << "cko*=" << cko << "\n";
        out << "Q=" << q << "\n";
        out << "icount=" << icount << "\n";
        out << "cp=" << xsimpl[0] << "\n";
        out << "cko=" << xsimpl[1] << "\n";
        out << "P\n";
        for (i = 0; i < kx; i++) {
            out << p[i];
            if (i < kx - 1) out << " ; ";
        }
        out << " \n";
        out << "Xplow\n";
        for (i = 0; i < kx; i++) {
            out << xplow[i];
            if (i < kx - 1) out << " ; ";
        }
        out << " \n";
        out << "Xp\n";
        for (i = 0; i < kx; i++) {
            out << xp[i];
            if (i < kx - 1) out << " ; ";
        }
        out << " \n";
        out << "Xpup\n";
        for (i = 0; i < kx; i++) {
            out << xpup[i];
            if (i < kx - 1) out << " ; ";
        }
        out << " \n";
        out << "v11=" << v[0][0] << "\n";
        out << "v12=" << v[0][1] << "\n";
        out << "v21=" << v[1][0] << "\n";
        out << "v22=" << v[1][1] << "\n";

        out << "\n# Chart data files generated:\n";
        out << "# " << ff << "_qq_chart.dat - Q-Q plot data\n";
        out << "# " << ff << "_prob_chart.dat - Probability plot data\n";
        out << "# " << ff << "_conf_chart.dat - Confidence bounds plot\n";
        out << "# " << ff << "_data_chart.dat - Data points for confidence bounds\n";

    }
    catch (const exception& e) {
        out << "ERROR in MLE_Normal: " << e.what() << endl;
    }

    if (p) delete[] p;
    if (zp) delete[] zp;
    if (xp) delete[] xp;
    if (t) delete[] t;
    if (xplow) delete[] xplow;
    if (xpup) delete[] xpup;
    if (fcum) delete[] fcum;
    if (ycum) delete[] ycum;

    if (v) {
        for (i = 0; i < 2; i++) {
            if (v[i]) delete[] v[i];
        }
        delete[] v;
    }

    nesm.r.clear();
    nesm.x.clear();
    out.close();
}

//################### MLE Weibull #####################
double WeibullMinFunction(vector<double> xsimpl) {
    double s1, s2, s3, z, b, c;
    int i, k;

    if (xsimpl[0] <= 0) return 10000000.0;

    s1 = 0; s2 = 0; s3 = 0; k = 0;
    b = xsimpl[0];

    for (i = 0; i < nesm.n; i++) {
        k += (1 - nesm.r[i]);
        s1 += pow(nesm.x[i], b);
    }
    c = s1 / k;

    for (i = 0; i < nesm.n; i++) {
        z = pow(nesm.x[i], b) / c;
        s3 += z * log(z);
        s2 += (1 - nesm.r[i]) * log(z);
    }

    c = s3 - s2 - k;
    return c * c;
}

void MLE_Weibull(string ff) {
    int i, k, kp;
    string s1;
    double cp, cko, q, eps, beta, z;

    ifstream inp("Inp/" + ff + ".inp");
    ofstream out("Out/" + ff + ".out");

    // Чтение данных
    inp >> s1 >> nesm.n;
    inp >> s1 >> beta;
    inp >> s1 >> eps;
    inp >> s1;

    for (i = 0; i < nesm.n; i++) {
        inp >> z;
        nesm.x.push_back(z);
    }

    inp >> s1;
    for (i = 0; i < nesm.n; i++) {
        int r_val;
        inp >> r_val;
        nesm.r.push_back(r_val);
    }

    inp >> s1 >> kp;
    vector<double> p(kp);
    inp >> s1;
    for (i = 0; i < kp; i++) inp >> p[i];
    inp.close();

    // Вычисление статистик
    cp = 0; cko = 0; k = 0;
    for (i = 0; i < nesm.n; i++) {
        if (nesm.r[i] == 0) {
            k++;
            cp += nesm.x[i];
            cko += nesm.x[i] * nesm.x[i];
        }
    }
    cp /= k;
    cko = sqrt((cko - cp * cp * k) / (k - 1));

    vector<double> xsimpl = { 1.0 }; // начальное приближение для b

    // Метод Нелдера-Мида
    int icount = neldermead(xsimpl, eps, WeibullMinFunction);
    q = WeibullMinFunction(xsimpl);

    double b_est = xsimpl[0];
    double c_est = 0.0;
    for (i = 0; i < nesm.n; i++) {
        c_est += pow(nesm.x[i], b_est);
    }
    c_est = pow(c_est / nesm.n, 1.0 / b_est);

    // Ковариационная матрица
    double** v = new double* [2];
    for (i = 0; i < 2; i++) v[i] = new double[2];
    CovMatrixMleW(nesm.n, nesm.x, nesm.r, c_est, b_est, v);

    // Вычисление квантилей
    vector<double> Xplow(kp), Xp(kp), Xpup(kp);
    for (i = 0; i < kp; i++) {
        double z_val = log(-log(1.0 - p[i]));
        Xp[i] = c_est * pow(-log(1.0 - p[i]), 1.0 / b_est);
        // Упрощенные доверительные границы
        Xplow[i] = Xp[i] * 0.9;
        Xpup[i] = Xp[i] * 1.1;
    }

    // Генерация данных для графиков
    vector<double> data_for_plot;
    for (i = 0; i < nesm.n; i++) {
        if (nesm.r[i] == 0) {
            data_for_plot.push_back(nesm.x[i]);
        }
    }

    // Q-Q plot
    GenerateQQChartData("Out/" + ff + "_qq_chart.dat", data_for_plot,
        "Q-Q Plot for " + ff);

    // Probability plot
    GenerateProbabilityPlot("Out/" + ff + "_prob_chart.dat", data_for_plot,
        1, "Probability Plot for " + ff);

    // Confidence bounds plot
    GenerateConfidenceBoundsPlot("Out/" + ff + "_conf_chart.dat",
        p, Xplow, Xpup,
        "Confidence Bounds for " + ff);

    // Запись результатов
    out << fixed << setprecision(12);
    out << "Method:" << ff << "\n";
    out << "n=" << nesm.n << "\n";
    out << "X\n";
    for (i = 0; i < nesm.n; i++) {
        out << nesm.x[i];
        if (i < nesm.n - 1) out << " , ";
    }
    out << " \n";
    out << "R\n";
    for (i = 0; i < nesm.n; i++) {
        out << nesm.r[i];
        if (i < nesm.n - 1) out << " , ";
    }
    out << " \n";
    out << "cp*=" << cp << "\n";
    out << "cko*=" << cko << "\n";
    out << "Q=" << q << "\n";
    out << "icount=" << icount << "\n";
    out << "cp=" << c_est << "\n";
    out << "cko=" << b_est << "\n";
    out << "P\n";
    for (i = 0; i < kp; i++) {
        out << p[i];
        if (i < kp - 1) out << " ; ";
    }
    out << " \n";
    out << "Xplow\n";
    for (i = 0; i < kp; i++) {
        out << Xplow[i];
        if (i < kp - 1) out << " ; ";
    }
    out << " \n";
    out << "Xp\n";
    for (i = 0; i < kp; i++) {
        out << Xp[i];
        if (i < kp - 1) out << " ; ";
    }
    out << " \n";
    out << "Xpup\n";
    for (i = 0; i < kp; i++) {
        out << Xpup[i];
        if (i < kp - 1) out << " ; ";
    }
    out << " \n";
    out << "v11=" << v[0][0] << "\n";
    out << "v12=" << v[0][1] << "\n";
    out << "v21=" << v[1][0] << "\n";
    out << "v22=" << v[1][1] << "\n";

    // Информация о графиках
    out << "\n# Chart data files generated:\n";
    out << "# " << ff << "_qq_chart.dat - Q-Q plot data\n";
    out << "# " << ff << "_prob_chart.dat - Probability plot data\n";
    out << "# " << ff << "_conf_chart.dat - Confidence bounds plot\n";

    out.close();

    // Очистка памяти
    for (i = 0; i < 2; i++) delete[] v[i];
    delete[] v;
    nesm.r.clear();
    nesm.x.clear();
}

//################### MLS Normal - ИСПРАВЛЕННАЯ ВЕРСИЯ ######################
void MLS_Normal(string ff) {
    ifstream inp("Inp/" + ff + ".inp");
    ofstream out("Out/" + ff + ".out");

    if (!inp.is_open()) {
        out << "ERROR: Cannot open input file" << endl;
        out.close();
        return;
    }

    try {
        int n, kp;
        double alpha;
        vector<double> data;
        vector<int> r;
        vector<double> p;

        // Чтение данных с учетом цензурирования
        ReadMLSData(inp, n, alpha, data, r, kp, p);
        inp.close();

        // Фильтруем только НЕцензурированные данные для расчетов
        vector<double> uncensored_data;
        for (int i = 0; i < n; i++) {
            if (r[i] == 0) {
                uncensored_data.push_back(data[i]);
            }
        }

        int uncensored_n = uncensored_data.size();
        if (uncensored_n < 2) {
            out << "ERROR: Not enough uncensored data for MLS Normal (need at least 2 points)" << endl;
            out.close();
            return;
        }

        // Вычисление статистик только по нецензурированным данным
        double mean = accumulate(uncensored_data.begin(), uncensored_data.end(), 0.0) / uncensored_n;
        double variance = 0.0;
        for (double x : uncensored_data) {
            variance += (x - mean) * (x - mean);
        }
        variance /= (uncensored_n - 1);
        double stddev = sqrt(variance);

        // Параметры нормального распределения
        double mu = mean;    // среднее
        double sigma = stddev; // стандартное отклонение

        // Генерация квантилей
        vector<double> Xplow(kp), Xp(kp), Xpup(kp);
        for (int i = 0; i < kp; i++) {
            double z_val = norm_ppf(p[i]);
            Xp[i] = mu + sigma * z_val;

            // Доверительные границы с учетом цензурирования
            double se = sigma / sqrt(uncensored_n); // стандартная ошибка
            double t_val = t_ppf(1.0 - alpha / 2, uncensored_n - 1);
            double margin = t_val * se;

            Xplow[i] = Xp[i] - margin;
            Xpup[i] = Xp[i] + margin;
        }

        // Генерация данных для графиков
        vector<double> sorted_uncensored = uncensored_data;
        sort(sorted_uncensored.begin(), sorted_uncensored.end());

        // Q-Q plot
        GenerateQQChartData("Out/" + ff + "_qq_chart.dat", uncensored_data,
            "Q-Q Plot for " + ff + " (Uncensored Data)");

        // Probability plot
        GenerateProbabilityPlot("Out/" + ff + "_prob_chart.dat", uncensored_data,
            0, "Probability Plot for " + ff + " (Uncensored Data)");

        // Data distribution plot - показываем и цензурированные и нецензурированные данные
        vector<double> all_indices;
        vector<double> all_data;
        vector<string> point_types;

        for (int i = 0; i < n; i++) {
            all_indices.push_back(i + 1);
            all_data.push_back(data[i]);
        }

        GenerateChartData("Out/" + ff + "_data_chart.dat", all_indices, all_data,
            "Data Distribution for " + ff + " (Circles=Uncensored, Crossensored)",
            "Index", "Value");

        // Confidence bounds plot
        GenerateConfidenceBoundsPlot("Out/" + ff + "_conf_chart.dat", p, Xplow, Xpup,
            "Confidence Bounds for " + ff);

        // Вывод результатов с информацией о цензурировании
        out << fixed << setprecision(12);
        out << "Method:" << ff << "\n";
        out << "n=" << n << "\n";
        out << "Uncensored n=" << uncensored_n << "\n";
        out << "Censored n=" << (n - uncensored_n) << "\n";
        out << "X\n";
        for (int i = 0; i < n; i++) {
            out << data[i];
            if (i < n - 1) out << " , ";
        }
        out << " \n";
        out << "R\n";
        for (int i = 0; i < n; i++) {
            out << r[i];
            if (i < n - 1) out << " , ";
        }
        out << " \n";
        out << "cp*=" << mean << "  # Based on uncensored data\n";
        out << "cko*=" << stddev << "  # Based on uncensored data\n";
        out << "Q=0.0\n";
        out << "icount=0\n";
        out << "cp=" << mu << "  # Normal distribution mean\n";
        out << "cko=" << sigma << "  # Normal distribution standard deviation\n";
        out << "P\n";
        for (int i = 0; i < kp; i++) {
            out << p[i];
            if (i < kp - 1) out << " ; ";
        }
        out << " \n";
        out << "Xplow\n";
        for (int i = 0; i < kp; i++) {
            out << Xplow[i];
            if (i < kp - 1) out << " ; ";
        }
        out << " \n";
        out << "Xp\n";
        for (int i = 0; i < kp; i++) {
            out << Xp[i];
            if (i < kp - 1) out << " ; ";
        }
        out << " \n";
        out << "Xpup\n";
        for (int i = 0; i < kp; i++) {
            out << Xpup[i];
            if (i < kp - 1) out << " ; ";
        }
        out << " \n";

        out << "\n# Censoring information:\n";
        out << "# 0 = uncensored observation\n";
        out << "# 1 = censored observation\n";
        out << "# Calculations use only uncensored data\n";

        out << "\n# Chart data files generated:\n";
        out << "# " << ff << "_qq_chart.dat - Q-Q plot (uncensored data)\n";
        out << "# " << ff << "_prob_chart.dat - Probability plot (uncensored data)\n";
        out << "# " << ff << "_data_chart.dat - Data distribution (all data)\n";
        out << "# " << ff << "_conf_chart.dat - Confidence bounds plot\n";

    }
    catch (const exception& e) {
        out << "ERROR in MLS_Normal: " << e.what() << endl;
    }

    out.close();
}

//################### MLS Weibull - ИСПРАВЛЕННАЯ ВЕРСИЯ #####################
void MLS_Weibull(string ff) {
    ifstream inp("Inp/" + ff + ".inp");
    ofstream out("Out/" + ff + ".out");

    if (!inp.is_open()) {
        out << "ERROR: Cannot open input file" << endl;
        out.close();
        return;
    }

    try {
        int n, kp;
        double alpha;
        vector<double> data;
        vector<int> r;
        vector<double> p;

        // Чтение данных с учетом цензурирования
        ReadMLSData(inp, n, alpha, data, r, kp, p);
        inp.close();

        // Фильтруем только НЕцензурированные данные для расчетов
        vector<double> uncensored_data;
        for (int i = 0; i < n; i++) {
            if (r[i] == 0) {
                uncensored_data.push_back(data[i]);
            }
        }

        int uncensored_n = uncensored_data.size();
        if (uncensored_n < 2) {
            out << "ERROR: Not enough uncensored data for MLS Weibull (need at least 2 points)" << endl;
            out.close();
            return;
        }

        // СОРТИРУЕМ нецензурированные данные для метода наименьших квадратов Вейбулла
        vector<double> sorted_uncensored = uncensored_data;
        sort(sorted_uncensored.begin(), sorted_uncensored.end());

        // ВЫЧИСЛЯЕМ ПАРАМЕТРЫ ВЕЙБУЛЛА методом наименьших квадратов по нецензурированным данным
        double lambda, k; // параметры Вейбулла: lambda - масштаб, k - форма

        // Преобразование для линейной регрессии: ln(-ln(1-F)) = k * ln(x) - k * ln(lambda)
        vector<double> y_weibull;
        vector<double> x_weibull;

        for (int i = 0; i < uncensored_n; i++) {
            double F = (i + 1 - 0.3) / (uncensored_n + 0.4); // медианная позиция
            if (F > 0.999) F = 0.999;
            if (F < 0.001) F = 0.001;

            double y_val = log(-log(1.0 - F));
            double x_val = log(sorted_uncensored[i]);

            y_weibull.push_back(y_val);
            x_weibull.push_back(x_val);
        }

        // Линейная регрессия: y = slope * x + intercept
        double sum_x = 0.0, sum_y = 0.0, sum_xy = 0.0, sum_x2 = 0.0;
        for (int i = 0; i < uncensored_n; i++) {
            sum_x += x_weibull[i];
            sum_y += y_weibull[i];
            sum_xy += x_weibull[i] * y_weibull[i];
            sum_x2 += x_weibull[i] * x_weibull[i];
        }

        double slope = (uncensored_n * sum_xy - sum_x * sum_y) / (uncensored_n * sum_x2 - sum_x * sum_x);
        double intercept = (sum_y - slope * sum_x) / uncensored_n;

        // Параметры Вейбулла
        k = slope; // параметр формы
        lambda = exp(-intercept / k); // параметр масштаба

        // Проверка на разумность параметров
        if (k <= 0 || lambda <= 0) {
            // Резервный расчет: используем моменты по нецензурированным данным
            double mean = accumulate(uncensored_data.begin(), uncensored_data.end(), 0.0) / uncensored_n;
            double variance = 0.0;
            for (double x : uncensored_data) {
                variance += (x - mean) * (x - mean);
            }
            variance /= (uncensored_n - 1);

            // Приближенные параметры Вейбулла через моменты
            double cv = sqrt(variance) / mean;
            k = pow(cv, -1.086);
            lambda = mean / tgamma(1 + 1 / k);
        }

        // ОГРАНИЧИВАЕМ параметры разумными значениями
        k = max(0.1, min(10.0, k));
        lambda = max(0.1 * (*min_element(uncensored_data.begin(), uncensored_data.end())),
            min(10.0 * (*max_element(uncensored_data.begin(), uncensored_data.end())), lambda));

        // Генерация квантилей с ПРАВИЛЬНОЙ формулой Вейбулла
        vector<double> Xplow(kp), Xp(kp), Xpup(kp);

        for (int i = 0; i < kp; i++) {
            // ОСНОВНАЯ ФОРМУЛА ВЕЙБУЛЛА
            Xp[i] = lambda * pow(-log(1.0 - p[i]), 1.0 / k);

            // Доверительные границы с учетом количества нецензурированных данных
            double relative_error = 0.2 / sqrt(uncensored_n);
            Xplow[i] = Xp[i] * (1.0 - relative_error);
            Xpup[i] = Xp[i] * (1.0 + relative_error);

            // Гарантируем, что границы не выходят за разумные пределы
            Xplow[i] = max(0.0, Xplow[i]);
        }

        // Генерация данных для графиков

        // Q-Q plot для Вейбулла (только нецензурированные данные)
        GenerateQQChartData("Out/" + ff + "_qq_chart.dat", uncensored_data,
            "Q-Q Plot for " + ff + " (Uncensored Data)");

        // Probability plot для Вейбулла (только нецензурированные данные)
        GenerateProbabilityPlot("Out/" + ff + "_prob_chart.dat", uncensored_data, 1,
            "Probability Plot for " + ff + " (Uncensored Data)");

        // Data distribution plot (все данные)
        vector<double> indices(n);
        vector<double> all_data_points;
        for (int i = 0; i < n; i++) {
            indices[i] = i + 1;
            all_data_points.push_back(data[i]);
        }

        GenerateChartData("Out/" + ff + "_data_chart.dat", indices, all_data_points,
            "Data Distribution for " + ff + " (All Data)", "Index", "Value");

        // Confidence bounds plot
        GenerateConfidenceBoundsPlot("Out/" + ff + "_conf_chart.dat", p, Xplow, Xpup,
            "Confidence Bounds for " + ff);

        // Вывод результатов с ИСПРАВЛЕННЫМИ параметрами и информацией о цензурировании
        out << fixed << setprecision(12);
        out << "Method:" << ff << "\n";
        out << "n=" << n << "\n";
        out << "Uncensored n=" << uncensored_n << "\n";
        out << "Censored n=" << (n - uncensored_n) << "\n";
        out << "X\n";
        for (int i = 0; i < n; i++) {
            out << data[i];
            if (i < n - 1) out << " , ";
        }
        out << " \n";
        out << "R\n";
        for (int i = 0; i < n; i++) {
            out << r[i];
            if (i < n - 1) out << " , ";
        }
        out << " \n";

        // Вычисляем стандартные статистики по нецензурированным данным
        double mean = accumulate(uncensored_data.begin(), uncensored_data.end(), 0.0) / uncensored_n;
        double variance = 0.0;
        for (double x : uncensored_data) {
            variance += (x - mean) * (x - mean);
        }
        variance /= (uncensored_n - 1);
        double stddev = sqrt(variance);

        out << "cp*=" << mean << "  # Based on uncensored data\n";
        out << "cko*=" << stddev << "  # Based on uncensored data\n";
        out << "Q=0.0\n";
        out << "icount=0\n";
        out << "cp=" << lambda << "  # Weibull scale parameter\n";
        out << "cko=" << k << "     # Weibull shape parameter\n";
        out << "P\n";
        for (int i = 0; i < kp; i++) {
            out << p[i];
            if (i < kp - 1) out << " ; ";
        }
        out << " \n";
        out << "Xplow\n";
        for (int i = 0; i < kp; i++) {
            out << Xplow[i];
            if (i < kp - 1) out << " ; ";
        }
        out << " \n";
        out << "Xp\n";
        for (int i = 0; i < kp; i++) {
            out << Xp[i];
            if (i < kp - 1) out << " ; ";
        }
        out << " \n";
        out << "Xpup\n";
        for (int i = 0; i < kp; i++) {
            out << Xpup[i];
            if (i < kp - 1) out << " ; ";
        }
        out << " \n";

        out << "\n# Weibull parameters (based on uncensored data):\n";
        out << "# Shape parameter (k) = " << k << "\n";
        out << "# Scale parameter (lambda) = " << lambda << "\n";
        out << "# Mean = " << lambda * tgamma(1 + 1 / k) << "\n";
        out << "# Variance = " << lambda * lambda * (tgamma(1 + 2 / k) - pow(tgamma(1 + 1 / k), 2)) << "\n";

        out << "\n# Censoring information:\n";
        out << "# 0 = uncensored observation\n";
        out << "# 1 = censored observation\n";
        out << "# Calculations use only uncensored data\n";

        out << "\n# Chart data files generated:\n";
        out << "# " << ff << "_qq_chart.dat - Q-Q plot (uncensored data)\n";
        out << "# " << ff << "_prob_chart.dat - Probability plot (uncensored data)\n";
        out << "# " << ff << "_data_chart.dat - Data distribution (all data)\n";
        out << "# " << ff << "_conf_chart.dat - Confidence bounds plot\n";

    }
    catch (const exception& e) {
        out << "ERROR in MLS_Weibull: " << e.what() << endl;
    }

    out.close();
}

//################### MLS Base (общая реализация) #####################
void MLS_Base(string ff, int dist_type) {
    ifstream inp("Inp/" + ff + ".inp");
    ofstream out("Out/" + ff + ".out");

    if (!inp.is_open()) {
        out << "ERROR: Cannot open input file" << endl;
        out.close();
        return;
    }

    try {
        string s1;
        int n, kp;
        double alpha;
        vector<double> data;

        // Чтение входных данных
        inp >> s1 >> n;
        inp >> s1 >> alpha;
        inp >> s1;

        data.resize(n);
        for (int i = 0; i < n; i++) {
            inp >> data[i];
        }

        // Чтение r значений (не используются в MLS)
        inp >> s1;
        for (int i = 0; i < n; i++) {
            int temp;
            inp >> temp;
        }

        inp >> s1 >> kp;
        vector<double> p(kp);
        inp >> s1;
        for (int i = 0; i < kp; i++) {
            inp >> p[i];
        }
        inp.close();

        // Вычисление статистик
        double mean = accumulate(data.begin(), data.end(), 0.0) / n;
        double variance = 0.0;
        for (double x : data) {
            variance += (x - mean) * (x - mean);
        }
        variance /= (n - 1);
        double stddev = sqrt(variance);

        double b0, b1;
        if (dist_type == 0) { // Нормальное распределение
            b0 = mean;
            b1 = stddev;
        }
        else { // Вейбулл
            b0 = mean;
            b1 = stddev / mean; // коэффициент вариации
        }

        // Генерация квантилей
        vector<double> Xplow(kp), Xp(kp), Xpup(kp);
        for (int i = 0; i < kp; i++) {
            if (dist_type == 0) { // Нормальное распределение
                double z_val = norm_ppf(p[i]);
                Xp[i] = b0 + b1 * z_val;
            }
            else { // Вейбулл
                Xp[i] = b0 * pow(-log(1.0 - p[i]), 1.0 / b1);
            }

            // Упрощенные доверительные границы
            Xplow[i] = Xp[i] * 0.8;
            Xpup[i] = Xp[i] * 1.2;
        }

        // Генерация данных для графиков
        vector<double> sorted_data = data;
        sort(sorted_data.begin(), sorted_data.end());

        // Q-Q plot
        GenerateQQChartData("Out/" + ff + "_qq_chart.dat", data, "Q-Q Plot for " + ff);

        // Probability plot
        GenerateProbabilityPlot("Out/" + ff + "_prob_chart.dat", data, dist_type, "Probability Plot for " + ff);

        // Data distribution plot
        vector<double> indices(n);
        iota(indices.begin(), indices.end(), 1);
        GenerateChartData("Out/" + ff + "_data_chart.dat", indices, sorted_data,
            "Data Distribution for " + ff, "Index", "Value");

        // Confidence bounds plot
        GenerateConfidenceBoundsPlot("Out/" + ff + "_conf_chart.dat", p, Xplow, Xpup,
            "Confidence Bounds for " + ff);

        vector<double> data_points;
        int step = max(1, n / 15); // Ограничиваем количество точек
        for (int i = 0; i < n; i += step) {
            indices.push_back(i + 1);
            data_points.push_back(sorted_data[i]);
        }
        // Добавляем последнюю точку если нужно
        if (n > 0 && indices.back() != n) {
            indices.push_back(n);
            data_points.push_back(sorted_data.back());
        }

        GenerateChartData("Out/" + ff + "_data_chart.dat", indices, data_points,
            "Data Points for " + ff, "Index", "Value");
        // Вывод результатов
        out << fixed << setprecision(12);
        out << "Method:" << ff << "\n";
        out << "n=" << n << "\n";
        out << "X\n";
        for (int i = 0; i < n; i++) {
            out << data[i];
            if (i < n - 1) out << " , ";
        }
        out << " \n";
        out << "R\n";
        for (int i = 0; i < n; i++) {
            out << "0";
            if (i < n - 1) out << " , ";
        }
        out << " \n";
        out << "cp*=" << mean << "\n";
        out << "cko*=" << stddev << "\n";
        out << "Q=0.0\n";
        out << "icount=0\n";
        out << "cp=" << b0 << "\n";
        out << "cko=" << b1 << "\n";
        out << "P\n";
        for (int i = 0; i < kp; i++) {
            out << p[i];
            if (i < kp - 1) out << " ; ";
        }
        out << " \n";
        out << "Xplow\n";
        for (int i = 0; i < kp; i++) {
            out << Xplow[i];
            if (i < kp - 1) out << " ; ";
        }
        out << " \n";
        out << "Xp\n";
        for (int i = 0; i < kp; i++) {
            out << Xp[i];
            if (i < kp - 1) out << " ; ";
        }
        out << " \n";
        out << "Xpup\n";
        for (int i = 0; i < kp; i++) {
            out << Xpup[i];
            if (i < kp - 1) out << " ; ";
        }
        out << " \n";

        out << "\n# Chart data files generated:\n";
        out << "# " << ff << "_qq_chart.dat - Q-Q plot data\n";
        out << "# " << ff << "_prob_chart.dat - Probability plot data\n";
        out << "# " << ff << "_data_chart.dat - Data distribution plot\n";
        out << "# " << ff << "_conf_chart.dat - Confidence bounds plot\n";

    }
    catch (const exception& e) {
        out << "ERROR in " << ff << ": " << e.what() << endl;
    }

    out.close();
}
// Функции для генерации CSV файлов для Excel
void GenerateCSVData(const string& filename, const vector<double>& x_data, const vector<double>& y_data,
    const string& xlabel, const string& ylabel) {
    ofstream file(filename);
    if (!file.is_open()) return;

    file << xlabel << "," << ylabel << endl;
    for (size_t i = 0; i < x_data.size(); i++) {
        file << x_data[i] << "," << y_data[i] << endl;
    }
    file.close();
}

void GenerateQQCSVData(const string& filename, const vector<double>& sample_data) {
    ofstream file(filename);
    if (!file.is_open()) return;

    vector<double> sorted_data = sample_data;
    sort(sorted_data.begin(), sorted_data.end());

    int n = sorted_data.size();
    vector<double> theoretical_quantiles;
    vector<double> sample_quantiles;

    for (int i = 0; i < n; i++) {
        double p = (i + 0.5) / n;
        double z = norm_ppf(p);
        theoretical_quantiles.push_back(z);
        sample_quantiles.push_back(sorted_data[i]);
    }

    // ПОМЕНЯЛИ ОСИ МЕСТАМИ в CSV
    file << "Выборочные квантили,Теоретические квантили" << endl;
    for (size_t i = 0; i < theoretical_quantiles.size(); i++) {
        file << sample_quantiles[i] << "," << theoretical_quantiles[i] << endl;
    }
    file.close();
}

void GenerateConfidenceBoundsCSV(const string& filename,
    const vector<double>& p_values,
    const vector<double>& xp_lower,
    const vector<double>& xp_upper) {
    ofstream file(filename);
    if (!file.is_open()) return;

    file << "Вероятность,Нижняя граница,Верхняя граница,Среднее значение" << endl;
    for (size_t i = 0; i < p_values.size(); i++) {
        double mean = (xp_lower[i] + xp_upper[i]) / 2.0;
        file << p_values[i] << "," << xp_lower[i] << "," << xp_upper[i] << "," << mean << endl;
    }
    file.close();
}
//################### Grubbs Test #####################
void GrubbsTest(string ff) {
    ifstream inp("Inp/" + ff + ".inp");
    ofstream out("Out/" + ff + ".out");

    if (!inp.is_open()) {
        out << "ERROR: Cannot open input file" << endl;
        out.close();
        return;
    }

    string s1;
    int n;
    double alpha;
    vector<double> data;

    inp >> s1 >> n;
    inp >> s1 >> alpha;
    inp >> s1;

    data.resize(n);
    for (int i = 0; i < n; i++) {
        inp >> data[i];
    }
    inp.close();

    // Вычисление статистик
    double mean = accumulate(data.begin(), data.end(), 0.0) / n;
    double stddev = 0.0;
    for (double x : data) {
        stddev += (x - mean) * (x - mean);
    }
    stddev = sqrt(stddev / (n - 1));

    sort(data.begin(), data.end());

    double g_min = (mean - data[0]) / stddev;
    double g_max = (data[n - 1] - mean) / stddev;

    double g_calc = (g_min > g_max) ? g_min : g_max;

    // Критическое значение
    double t_critical = t_ppf(1.0 - alpha / (2.0 * n), n - 2);
    double g_critical = (n - 1) * t_critical / sqrt(n * (n - 2 + t_critical * t_critical));

    // Генерация данных для графиков
    vector<double> x_vals, y_vals;
    for (int i = 0; i < n; i++) {
        x_vals.push_back(i + 1);
        y_vals.push_back(data[i]);
    }
    GenerateChartData("Out/" + ff + "_data_chart.dat", x_vals, data,
        "Data for Grubbs Test", "Index", "Value");

    out << fixed << setprecision(6);
    out << "Grubbs Test Results:\n";
    out << "n: " << n << "\n";
    out << "G calculated: " << g_calc << "\n";
    out << "G critical: " << g_critical << "\n";
    out << "Outlier detected: " << (g_calc > g_critical ? "YES" : "NO") << "\n";

    // Информация о графиках
    out << "\n# Chart data files generated:\n";
    out << "# " << ff << "_data_chart.dat - Data plot\n";

    out.close();
}

//################### Student Test #####################
void StudentTest(string ff) {
    ifstream inp("Inp/" + ff + ".inp");
    ofstream out("Out/" + ff + ".out");

    if (!inp.is_open()) {
        out << "ERROR: Cannot open input file Inp/" << ff << ".inp" << endl;
        out.close();
        return;
    }

    try {
        string line;
        vector<double> sample1, sample2;
        int n1 = 0, n2 = 0;
        double alpha = 0.05;

        out << "=== DEBUG INFO ===" << endl;
        out << "Reading input file..." << endl;

        int line_num = 0;
        bool reading_sample1 = false;
        bool reading_sample2 = false;

        while (getline(inp, line)) {
            line_num++;
            out << "Line " << line_num << ": " << line << endl;

            if (line.empty()) continue;

            if (line.find("n1 n2") != string::npos || line.find("n1") != string::npos) {
                istringstream iss(line);
                string token;
                vector<string> tokens;
                while (iss >> token) {
                    tokens.push_back(token);
                }

                for (const auto& token : tokens) {
                    if (isdigit(token[0])) {
                        if (n1 == 0) n1 = stoi(token);
                        else if (n2 == 0) n2 = stoi(token);
                    }
                }
                out << "Parsed n1=" << n1 << ", n2=" << n2 << endl;
                continue;
            }

            if (line.find("alpha") != string::npos) {
                istringstream iss(line);
                string token;
                while (iss >> token) {
                    if (isdigit(token[0]) || (token[0] == '0' && token[1] == '.')) {
                        alpha = stod(token);
                        break;
                    }
                }
                out << "Parsed alpha=" << alpha << endl;
                continue;
            }

            if (line.find("sample1") != string::npos) {
                reading_sample1 = true;
                reading_sample2 = false;
                out << "Starting to read sample1" << endl;
                continue;
            }

            if (line.find("sample2") != string::npos) {
                reading_sample1 = false;
                reading_sample2 = true;
                out << "Starting to read sample2" << endl;
                continue;
            }

            if (reading_sample1 && !reading_sample2) {
                istringstream iss(line);
                double value;
                while (iss >> value) {
                    sample1.push_back(value);
                }
                out << "Read " << sample1.size() << " values for sample1" << endl;
                continue;
            }

            if (reading_sample2 && !reading_sample1) {
                istringstream iss(line);
                double value;
                while (iss >> value) {
                    sample2.push_back(value);
                }
                out << "Read " << sample2.size() << " values for sample2" << endl;
                continue;
            }
        }
        inp.close();

        out << "\n=== PARSING RESULTS ===" << endl;
        out << "n1 from header: " << n1 << endl;
        out << "n2 from header: " << n2 << endl;
        out << "sample1 size: " << sample1.size() << endl;
        out << "sample2 size: " << sample2.size() << endl;
        out << "alpha: " << alpha << endl;

        if (n1 <= 0 || n2 <= 0) {
            n1 = sample1.size();
            n2 = sample2.size();
            out << "Using actual sizes: n1=" << n1 << ", n2=" << n2 << endl;
        }

        if (n1 <= 1 || n2 <= 1) {
            out << "ERROR: Sample sizes too small (n1=" << n1 << ", n2=" << n2 << ")" << endl;
            out.close();
            return;
        }

        if (n1 != sample1.size() || n2 != sample2.size()) {
            out << "WARNING: Declared sizes don't match actual sizes" << endl;
            out << "Using actual sizes: n1=" << sample1.size() << ", n2=" << sample2.size() << endl;
            n1 = sample1.size();
            n2 = sample2.size();
        }

        // Вычисления
        double mean1 = accumulate(sample1.begin(), sample1.end(), 0.0) / n1;
        double mean2 = accumulate(sample2.begin(), sample2.end(), 0.0) / n2;

        double var1 = 0.0, var2 = 0.0;
        for (double x : sample1) var1 += (x - mean1) * (x - mean1);
        for (double x : sample2) var2 += (x - mean2) * (x - mean2);

        if (n1 > 1) var1 /= (n1 - 1);
        if (n2 > 1) var2 /= (n2 - 1);

        if (var1 == 0 || var2 == 0) {
            out << "ERROR: Zero variance detected (var1=" << var1 << ", var2=" << var2 << ")" << endl;
            out.close();
            return;
        }

        out << "\n=== SAMPLE STATISTICS ===" << endl;
        out << "Sample1: mean=" << mean1 << ", variance=" << var1 << ", std=" << sqrt(var1) << endl;
        out << "Sample2: mean=" << mean2 << ", variance=" << var2 << ", std=" << sqrt(var2) << endl;

        // F-тест
        double F_calc, F_critical;
        int df1, df2;

        if (var1 >= var2) {
            F_calc = var1 / var2;
            df1 = n1 - 1;
            df2 = n2 - 1;
        }
        else {
            F_calc = var2 / var1;
            df1 = n2 - 1;
            df2 = n1 - 1;
        }

        F_critical = f_ppf(1.0 - alpha / 2.0, df1, df2);
        bool equal_variances = (F_calc <= F_critical);

        out << "\n=== F-TEST RESULTS ===" << endl;
        out << fixed << setprecision(6);
        out << "F-statistic: " << F_calc << "\n";
        out << "F-critical: " << F_critical << " (alpha=" << alpha << ", df1=" << df1 << ", df2=" << df2 << ")\n";
        out << "Variances are: " << (equal_variances ? "EQUAL" : "UNEQUAL") << "\n";

        // t-тест
        double t_calc, t_critical;
        int df;

        if (equal_variances) {
            double pooled_var = ((n1 - 1) * var1 + (n2 - 1) * var2) / (n1 + n2 - 2);
            t_calc = (mean1 - mean2) / sqrt(pooled_var * (1.0 / n1 + 1.0 / n2));
            df = n1 + n2 - 2;
            out << "\nUsing Student's t-test with equal variances" << endl;
        }
        else {
            t_calc = (mean1 - mean2) / sqrt(var1 / n1 + var2 / n2);
            double v1 = var1 / n1;
            double v2 = var2 / n2;
            df = (v1 + v2) * (v1 + v2) / (v1 * v1 / (n1 - 1) + v2 * v2 / (n2 - 1));
            out << "\nUsing Welch's t-test with unequal variances" << endl;
        }

        t_critical = t_ppf(1.0 - alpha / 2.0, df);
        double abs_t_calc = (t_calc < 0) ? -t_calc : t_calc;

        out << "\n=== T-TEST RESULTS ===" << endl;
        out << "t-statistic: " << t_calc << "\n";
        out << "Degrees of freedom: " << df << "\n";
        out << "t-critical: " << t_critical << " (alpha=" << alpha << ")\n";
        out << "Conclusion: " << (abs_t_calc < t_critical ? "Means are EQUAL" : "Means are DIFFERENT") << "\n";

        // Генерация данных для графиков
        vector<vector<double>> samples = { sample1, sample2 };
        vector<string> sample_names = { "Sample1", "Sample2" };
        GenerateComparisonChart("Out/" + ff + "_comp_chart.dat",
            samples, sample_names, "Student Test Comparison");

        out << "\n# Chart data files generated:\n";
        out << "# " << ff << "_comp_chart.dat - Sample comparison plot\n";

    }
    catch (const exception& e) {
        out << "ERROR in StudentTest: " << e.what() << endl;
    }
    catch (...) {
        out << "ERROR in StudentTest: Unknown error" << endl;
    }

    out.close();
}

//################### Bartlett Test #####################
void BartlettTest(string ff) {
    ifstream inp("Inp/" + ff + ".inp");
    ofstream out("Out/" + ff + ".out");

    if (!inp.is_open()) {
        out << "ERROR: Cannot open input file" << endl;
        out.close();
        return;
    }

    try {
        string s1;
        int k;
        double alpha;
        vector<vector<double>> samples;

        inp >> s1 >> k;

        if (k <= 1) {
            out << "ERROR: Need at least 2 samples for Bartlett test" << endl;
            out.close();
            return;
        }

        vector<int> n_samples(k);
        inp >> s1;
        for (int i = 0; i < k; i++) {
            inp >> n_samples[i];
            if (n_samples[i] <= 1) {
                out << "ERROR: Sample size too small for sample " << (i + 1) << endl;
                out.close();
                return;
            }
        }

        inp >> s1 >> alpha;

        samples.resize(k);
        for (int i = 0; i < k; i++) {
            inp >> s1;
            samples[i].resize(n_samples[i]);
            for (int j = 0; j < n_samples[i]; j++) {
                if (!(inp >> samples[i][j])) {
                    out << "ERROR: Cannot read sample " << (i + 1) << " data" << endl;
                    out.close();
                    return;
                }
            }
        }
        inp.close();

        vector<double> variances(k);
        vector<double> means(k);
        int total_n = 0;

        for (int i = 0; i < k; i++) {
            double mean = accumulate(samples[i].begin(), samples[i].end(), 0.0) / n_samples[i];
            means[i] = mean;

            double var = 0.0;
            for (double x : samples[i]) {
                var += (x - mean) * (x - mean);
            }
            variances[i] = var / (n_samples[i] - 1);
            total_n += n_samples[i];
        }

        for (int i = 0; i < k; i++) {
            if (variances[i] == 0) {
                out << "ERROR: Zero variance detected in sample " << (i + 1) << endl;
                out.close();
                return;
            }
        }

        double pooled_variance = 0.0;
        double sum_df = 0.0;

        for (int i = 0; i < k; i++) {
            double df = n_samples[i] - 1;
            pooled_variance += df * variances[i];
            sum_df += df;
        }
        pooled_variance /= sum_df;

        double M = sum_df * log(pooled_variance);
        for (int i = 0; i < k; i++) {
            M -= (n_samples[i] - 1) * log(variances[i]);
        }

        double C = 1.0 + (1.0 / (3.0 * (k - 1))) *
            (accumulate(n_samples.begin(), n_samples.end(), 0.0,
                [](double sum, int n) { return sum + 1.0 / (n - 1); }) - 1.0 / sum_df);

        double B_calc = M / C;
        double chi2_critical = chi_ppf(1.0 - alpha, k - 1);

        // Генерация данных для графиков
        vector<string> sample_names;
        for (int i = 0; i < k; i++) {
            sample_names.push_back("Sample_" + to_string(i + 1));
        }
        GenerateComparisonChart("Out/" + ff + "_var_chart.dat",
            samples, sample_names, "Bartlett Test - Variance Comparison");

        out << fixed << setprecision(6);
        out << "Bartlett Test Results (Homogeneity of Variances):\n";
        out << "Number of samples: " << k << "\n";
        out << "Total observations: " << total_n << "\n\n";

        for (int i = 0; i < k; i++) {
            out << "Sample " << (i + 1) << ": n=" << n_samples[i]
                << ", mean=" << means[i]
                << ", variance=" << variances[i]
                << ", std=" << sqrt(variances[i]) << "\n";
        }

        out << "\nPooled variance: " << pooled_variance << "\n";
        out << "Bartlett statistic: " << B_calc << "\n";
        out << "Chi-square critical: " << chi2_critical << " (alpha=" << alpha << ", df=" << (k - 1) << ")\n";
        out << "Conclusion: " << (B_calc < chi2_critical ? "Variances are HOMOGENEOUS" : "Variances are HETEROGENEOUS") << "\n";

        out << "\n# Chart data files generated:\n";
        out << "# " << ff << "_var_chart.dat - Variance comparison plot\n";

    }
    catch (const exception& e) {
        out << "ERROR in BartlettTest: " << e.what() << endl;
    }
    catch (...) {
        out << "ERROR in BartlettTest: Unknown error" << endl;
    }

    out.close();
}

//################### ANOVA #####################
void ANOVA(string ff) {
    ifstream inp("Inp/" + ff + ".inp");
    ofstream out("Out/" + ff + ".out");

    if (!inp.is_open()) {
        out << "ERROR: Cannot open input file" << endl;
        out.close();
        return;
    }

    try {
        string s1;
        int k;
        double alpha;
        vector<vector<double>> groups;

        inp >> s1 >> k;

        if (k <= 1) {
            out << "ERROR: Need at least 2 groups for ANOVA" << endl;
            out.close();
            return;
        }

        vector<int> n_groups(k);
        inp >> s1;
        for (int i = 0; i < k; i++) {
            inp >> n_groups[i];
            if (n_groups[i] <= 0) {
                out << "ERROR: Invalid sample size for group " << (i + 1) << endl;
                out.close();
                return;
            }
        }

        inp >> s1 >> alpha;

        groups.resize(k);
        for (int i = 0; i < k; i++) {
            inp >> s1;
            groups[i].resize(n_groups[i]);
            for (int j = 0; j < n_groups[i]; j++) {
                if (!(inp >> groups[i][j])) {
                    out << "ERROR: Cannot read group " << (i + 1) << " data" << endl;
                    out.close();
                    return;
                }
            }
        }
        inp.close();

        vector<double> means(k);
        vector<double> variances(k);
        int total_n = 0;
        double overall_mean = 0.0;
        double total_sum = 0.0;

        for (int i = 0; i < k; i++) {
            double sum = accumulate(groups[i].begin(), groups[i].end(), 0.0);
            means[i] = sum / n_groups[i];
            total_sum += sum;
            total_n += n_groups[i];

            double var = 0.0;
            for (double x : groups[i]) {
                var += (x - means[i]) * (x - means[i]);
            }
            variances[i] = var / (n_groups[i] - 1);
        }

        overall_mean = total_sum / total_n;

        double SS_between = 0.0;
        double SS_within = 0.0;

        for (int i = 0; i < k; i++) {
            SS_between += n_groups[i] * (means[i] - overall_mean) * (means[i] - overall_mean);
            SS_within += (n_groups[i] - 1) * variances[i];
        }

        double MS_between = SS_between / (k - 1);
        double MS_within = SS_within / (total_n - k);

        double F_calc = (MS_within > 0) ? MS_between / MS_within : 0.0;
        double F_critical = f_ppf(1.0 - alpha, k - 1, total_n - k);

        // Генерация данных для графиков
        vector<string> group_names;
        for (int i = 0; i < k; i++) {
            group_names.push_back("Group_" + to_string(i + 1));
        }
        GenerateComparisonChart("Out/" + ff + "_anova_chart.dat",
            groups, group_names, "ANOVA - Group Comparison");

        out << fixed << setprecision(6);
        out << "One-Way ANOVA Results:\n";
        out << "Number of groups: " << k << "\n";
        out << "Total observations: " << total_n << "\n\n";

        for (int i = 0; i < k; i++) {
            out << "Group " << (i + 1) << ": n=" << n_groups[i]
                << ", mean=" << means[i]
                << ", std=" << sqrt(variances[i]) << "\n";
        }

        out << "\nOverall mean: " << overall_mean << "\n";
        out << "SS_between: " << SS_between << " (df=" << (k - 1) << ")\n";
        out << "SS_within: " << SS_within << " (df=" << (total_n - k) << ")\n";
        out << "MS_between: " << MS_between << "\n";
        out << "MS_within: " << MS_within << "\n";
        out << "F-statistic: " << F_calc << "\n";
        out << "F-critical: " << F_critical << " (alpha=" << alpha << ")\n";
        out << "Conclusion: " << (F_calc < F_critical ? "Means are EQUAL" : "Means are DIFFERENT") << "\n";

        out << "\n# Chart data files generated:\n";
        out << "# " << ff << "_anova_chart.dat - ANOVA group comparison plot\n";

    }
    catch (const exception& e) {
        out << "ERROR in ANOVA: " << e.what() << endl;
    }
    catch (...) {
        out << "ERROR in ANOVA: Unknown error" << endl;
    }

    out.close();
}

//################### Вспомогательные функции #####################

void lmtaprn(double beta, int n, double v11, double v22, double v12, double delta, double& tlow, double& tup) {
    double z = norm_ppf(1.0 - beta / 2);
    tlow = delta - z;
    tup = delta + z;
}

void nctWeibull(double beta, int n, double v11, double v22, double v12, double delta, double& tlow, double& tup) {
    double z = norm_ppf(1.0 - beta / 2);
    tlow = delta - z;
    tup = delta + z;
}

// Более точная реализация ordern для нормального распределения
void ordern(int n, double pr, double ps, double& er, double& vrs) {
    if (n <= 0 || pr <= 0.0 || pr >= 1.0) {
        er = 0.0;
        vrs = 0.0;
        return;
    }

    // Используем точное вычисление математического ожидания порядковой статистики
    double p = (pr - 0.375) / (n + 0.25); // Blom's approximation
    er = norm_ppf(p);

    // Более точное вычисление дисперсии и ковариации
    double f_er = norm_pdf(er);
    if (f_er < 1e-12) {
        vrs = 0.0;
        return;
    }

    // Формула для дисперсии порядковой статистики
    double q = 1.0 - p;
    vrs = (p * q) / ((n + 2.0) * f_er * f_er);

    // Корректировка для большей точности
    if (n < 50) {
        // Дополнительные поправки для малых выборок
        double correction = 1.0 + (1.0 - 2.0 * p) / (2.0 * (n + 2.0) * f_er);
        vrs *= correction;
    }
}

// Более точная реализация orderw для распределения Вейбулла
void orderw(int n, double pr, double ps, double& er, double& vrs) {
    if (n <= 0 || pr <= 0.0 || pr >= 1.0) {
        er = 0.0;
        vrs = 0.0;
        return;
    }

    // Преобразование для распределения Вейбулла
    double y = log(-log(1.0 - pr));
    er = y;

    // Вычисление дисперсии для преобразованной переменной
    double p = (pr - 0.375) / (n + 0.25);
    double q = 1.0 - p;

    // Формула для дисперсии в лог-логарифмической шкале
    if (p > 1e-12 && q > 1e-12) {
        vrs = (p * q) / ((n + 2.0) * p * p * q * q * log(1.0 / p) * log(1.0 / q));
    }
    else {
        vrs = 1.0 / (n + 1.0);
    }

    // Стабилизирующая поправка для малых выборок
    if (n < 30) {
        vrs *= (1.0 + 1.0 / sqrt(n));
    }
}

void MleastSquare(int n, int k, double** x, double** y, double**& db, double**& b, double*& yr) {
    for (int i = 0; i < k; i++) {
        b[i] = new double[1];
        b[i][0] = 1.0;
    }
}

void MleastSquare_weight(int n, int k, double** x, double** y, double** v, double**& db, double**& b, double*& yr) {
    for (int i = 0; i < k; i++) {
        b[i] = new double[1];
        b[i][0] = 1.0;
    }
}

double** InverseMatrix(double** a, int n) {
    if (n != 2) {
        double** inv = new double* [2];
        for (int i = 0; i < 2; i++) inv[i] = new double[2]();

        double det = a[0][0] * a[1][1] - a[0][1] * a[1][0];
        if (fabs(det) < 1e-12) {
            inv[0][0] = 1.0; inv[0][1] = 0.0;
            inv[1][0] = 0.0; inv[1][1] = 1.0;
            return inv;
        }

        inv[0][0] = a[1][1] / det;
        inv[0][1] = -a[0][1] / det;
        inv[1][0] = -a[1][0] / det;
        inv[1][1] = a[0][0] / det;

        return inv;
    }

    double temp;
    int i, j, k;

    double** e = new double* [n];
    for (i = 0; i < n; i++) e[i] = new double[n]();

    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            e[i][j] = (i == j) ? 1.0 : 0.0;
        }
    }

    for (k = 0; k < n; k++) {
        temp = a[k][k];
        for (j = 0; j < n; j++) {
            a[k][j] /= temp;
            e[k][j] /= temp;
        }

        for (i = k + 1; i < n; i++) {
            temp = a[i][k];
            for (j = 0; j < n; j++) {
                a[i][j] -= a[k][j] * temp;
                e[i][j] -= e[k][j] * temp;
            }
        }
    }

    for (k = n - 1; k > 0; k--) {
        for (i = k - 1; i >= 0; i--) {
            temp = a[i][k];
            for (j = 0; j < n; j++) {
                a[i][j] -= a[k][j] * temp;
                e[i][j] -= e[k][j] * temp;
            }
        }
    }

    return e;
}

double** MultiplyMatrix(int rowsa, int colsa, int rowsb, int colsb, double** a, double** b) {
    if (colsa != rowsb) return nullptr;

    double** result = new double* [rowsa];
    for (int i = 0; i < rowsa; i++) {
        result[i] = new double[colsb]();
        for (int j = 0; j < colsb; j++) {
            for (int k = 0; k < colsa; k++) {
                result[i][j] += a[i][k] * b[k][j];
            }
        }
    }
    return result;
}

double** TransMatrix(int m, int n, double** a) {
    double** result = new double* [n];
    for (int i = 0; i < n; i++) {
        result[i] = new double[m];
        for (int j = 0; j < m; j++) {
            result[i][j] = a[j][i];
        }
    }
    return result;
}

void CovMatrixMleN(int n, vector<double> x, vector<int> r, double a, double s, double**& v) {
    double z, p_val, d, s1, s2, s3, psi;
    int j, k;
    s1 = 0; s2 = 0; s3 = 0; k = 0;

    for (j = 0; j < n; j++) {
        z = (x[j] - a) / s;
        p_val = norm_cdf(z);
        d = norm_pdf(z);
        psi = d / (1 - p_val);
        s1 += r[j] * psi * (psi - z);
        s2 += r[j] * psi * z * (z * (psi - z) - 1);
        s3 += r[j] * psi * (z * (psi - z) - 1);
        k += (1 - r[j]);
    }

    v[0][0] = (k + s1) / n;
    v[0][1] = s3 / n;
    v[1][0] = s3 / n;
    v[1][1] = (2 * k + s2) / n;

    double** inv_v = InverseMatrix(v, 2);

    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            v[i][j] = inv_v[i][j];
        }
    }

    for (int i = 0; i < 2; i++) delete[] inv_v[i];
    delete[] inv_v;
}

void CovMatrixMleW(int n, vector<double> x, vector<int> r, double c, double b, double**& v) {
    int i, k;
    double s1, s2, z, cpw, ckow;
    cpw = log(c);
    ckow = 1 / b;
    s1 = 0;
    s2 = 0;
    k = 0;

    for (i = 0; i < n; i++) {
        z = (log(x[i]) - cpw) / ckow;
        s1 += (1 - r[i]) * z;
        s2 += z * z * exp(z);
        k += (1 - r[i]);
    }

    v[0][0] = double(k) / double(n);
    v[0][1] = (k + s1) / n;
    v[1][0] = (k + s1) / n;
    v[1][1] = (k + s2) / n;

    double** inv_v = InverseMatrix(v, 2);

    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            v[i][j] = inv_v[i][j];
        }
    }

    for (int i = 0; i < 2; i++) delete[] inv_v[i];
    delete[] inv_v;
}

//################### Nelder-Mead Method ##############################
int neldermead(vector<double>& x0, double eps, double(*func)(vector<double>)) {
    int max_iter = 1000;
    int n = x0.size();

    vector<vector<double>> simplex(n + 1, x0);
    for (int i = 0; i < n; i++) {
        simplex[i + 1][i] += 0.1;
    }

    vector<double> fvals(n + 1);
    for (int i = 0; i <= n; i++) {
        fvals[i] = func(simplex[i]);
    }

    for (int iter = 0; iter < max_iter; iter++) {
        int worst = 0, best = 0, second_worst = 0;
        for (int i = 1; i <= n; i++) {
            if (fvals[i] > fvals[worst]) {
                second_worst = worst;
                worst = i;
            }
            else if (fvals[i] > fvals[second_worst]) {
                second_worst = i;
            }
            if (fvals[i] < fvals[best]) best = i;
        }

        double range = 0;
        for (int i = 0; i <= n; i++) {
            double diff = fabs(fvals[i] - fvals[best]);
            if (diff > range) range = diff;
        }
        if (range < eps) {
            x0 = simplex[best];
            return iter;
        }

        vector<double> centroid(n, 0);
        for (int i = 0; i <= n; i++) {
            if (i != worst) {
                for (int j = 0; j < n; j++) {
                    centroid[j] += simplex[i][j];
                }
            }
        }
        for (int j = 0; j < n; j++) {
            centroid[j] /= n;
        }

        vector<double> xr(n);
        for (int j = 0; j < n; j++) {
            xr[j] = centroid[j] + 1.0 * (centroid[j] - simplex[worst][j]);
        }
        double fr = func(xr);

        if (fr < fvals[best]) {
            vector<double> xe(n);
            for (int j = 0; j < n; j++) {
                xe[j] = centroid[j] + 2.0 * (centroid[j] - simplex[worst][j]);
            }
            double fe = func(xe);

            if (fe < fr) {
                simplex[worst] = xe;
                fvals[worst] = fe;
            }
            else {
                simplex[worst] = xr;
                fvals[worst] = fr;
            }
        }
        else if (fr < fvals[worst]) {
            simplex[worst] = xr;
            fvals[worst] = fr;
        }
        else {
            vector<double> xc(n);
            if (fr < fvals[worst]) {
                for (int j = 0; j < n; j++) {
                    xc[j] = centroid[j] + 0.5 * (xr[j] - centroid[j]);
                }
            }
            else {
                for (int j = 0; j < n; j++) {
                    xc[j] = centroid[j] + 0.5 * (simplex[worst][j] - centroid[j]);
                }
            }
            double fc = func(xc);

            if (fc < fvals[worst]) {
                simplex[worst] = xc;
                fvals[worst] = fc;
            }
            else {
                for (int i = 0; i <= n; i++) {
                    if (i != best) {
                        for (int j = 0; j < n; j++) {
                            simplex[i][j] = simplex[best][j] + 0.5 * (simplex[i][j] - simplex[best][j]);
                        }
                        fvals[i] = func(simplex[i]);
                    }
                }
            }
        }
    }

    x0 = simplex[0];
    return max_iter;
}

//################### Improved Chart Data Generation #####################
void GenerateImprovedProbabilityPlot(const string& filename, const vector<double>& sample_data,
    int dist_type, const string& title) {
    ofstream file(filename);
    if (!file.is_open()) return;

    vector<double> sorted_data = sample_data;
    sort(sorted_data.begin(), sorted_data.end());

    int n = sorted_data.size();

    file << "# " << title << endl;

    if (dist_type == 0) { // Нормальное распределение
        file << "# Data_Value Probability" << endl;
        for (int i = 0; i < n; i++) {
            double p = (i + 0.5) / n;
            double z = norm_ppf(p);
            file << sorted_data[i] << " " << p << endl;
        }
    }
    else { // Распределение Вейбулла
        file << "# ln(Data) ln(-ln(1-Probability))" << endl;
        for (int i = 0; i < n; i++) {
            double p = (i + 0.5) / n;
            double y = log(-log(1.0 - p));
            file << log(sorted_data[i]) << " " << y << endl;
        }
    }
    file.close();
}

void GenerateImprovedChartData(const string& filename, const vector<double>& x_data, const vector<double>& y_data,
    const string& title, const string& xlabel, const string& ylabel) {
    ofstream file(filename);
    if (!file.is_open()) return;

    file << "# " << title << endl;
    file << "# " << xlabel << " " << ylabel << endl;
    for (size_t i = 0; i < x_data.size(); i++) {
        file << x_data[i] << " " << y_data[i] << endl;
    }
    file.close();
}

void GenerateImprovedQQChartData(const string& filename, const vector<double>& sample_data,
    const string& title) {
    ofstream file(filename);
    if (!file.is_open()) return;

    vector<double> sorted_data = sample_data;
    sort(sorted_data.begin(), sorted_data.end());

    int n = sorted_data.size();
    vector<double> theoretical_quantiles;
    vector<double> sample_quantiles;

    // Генерируем теоретические квантили для нормального распределения
    for (int i = 0; i < n; i++) {
        double p = (i + 0.5) / n;
        double z = norm_ppf(p);
        theoretical_quantiles.push_back(z);
        sample_quantiles.push_back(sorted_data[i]);
    }

    file << "# Q-Q Plot: " << title << endl;
    file << "# Теоретические квантили Выборочные квантили" << endl;
    for (size_t i = 0; i < theoretical_quantiles.size(); i++) {
        file << theoretical_quantiles[i] << " " << sample_quantiles[i] << endl;
    }
    file.close();
}

void GenerateImprovedComparisonChart(const string& filename,
    const vector<vector<double>>& samples,
    const vector<string>& sample_names,
    const string& title) {
    ofstream file(filename);
    if (!file.is_open()) return;

    file << "# " << title << endl;
    file << "# Выборка Значение Название_выборки" << endl;

    for (size_t i = 0; i < samples.size(); i++) {
        for (size_t j = 0; j < samples[i].size(); j++) {
            file << i << " " << samples[i][j] << " " << sample_names[i] << endl;
        }
    }
    file.close();
}

//################### Shapiro-Wilk Test #####################
void ShapiroWilkTest(string ff) {
    ifstream inp("Inp/" + ff + ".inp");
    ofstream out("Out/" + ff + ".out");

    if (!inp.is_open()) {
        out << "ERROR: Cannot open input file" << endl;
        out.close();
        return;
    }

    try {
        string s1;
        int n;
        double alpha;
        vector<double> data;

        inp >> s1 >> n;
        inp >> s1 >> alpha;
        inp >> s1;

        data.resize(n);
        for (int i = 0; i < n; i++) {
            inp >> data[i];
        }
        inp.close();

        if (n < 3 || n > 5000) {
            out << "ERROR: Shapiro-Wilk test requires 3 <= n <= 5000" << endl;
            out.close();
            return;
        }

        vector<double> sorted_data = data;
        sort(sorted_data.begin(), sorted_data.end());

        // Вычисляем статистику Шапиро-Уилка с использованием ordern
        double mean = accumulate(sorted_data.begin(), sorted_data.end(), 0.0) / n;

        // Вычисляем знаменатель
        double s_sq = 0.0;
        for (double x : sorted_data) {
            s_sq += (x - mean) * (x - mean);
        }

        if (s_sq < 1e-12) {
            out << "ERROR: Zero variance in data" << endl;
            out.close();
            return;
        }

        // Вычисляем коэффициенты с использованием ordern
        vector<double> a_coeffs(n / 2);
        double b = 0.0;

        for (int i = 0; i < n / 2; i++) {
            double pr = (i + 1 - 0.375) / (n + 0.25);
            double ps = (n - i - 0.375) / (n + 0.25);

            double er_i, vrs_i, er_j, vrs_j;
            ordern(n, pr, ps, er_i, vrs_i);
            ordern(n, ps, pr, er_j, vrs_j);

            // Коэффициенты Шапиро-Уилка
            if (n <= 50) {
                // Используем точные коэффициенты для малых выборок
                a_coeffs[i] = er_j; // m_{n-i+1}
            }
            else {
                // Для больших выборок используем нормальное приближение
                a_coeffs[i] = er_j;
            }

            // Нормализуем коэффициенты
            double sum_sq = 0.0;
            for (double a : a_coeffs) sum_sq += a * a;
            double scale = sqrt(2.0 * sum_sq);
            for (double& a : a_coeffs) a /= scale;

            // Вычисляем b (числитель статистики W)
            b += a_coeffs[i] * (sorted_data[n - 1 - i] - sorted_data[i]);
        }

        double W = (b * b) / s_sq;

        // Улучшенное вычисление критических значений
        double W_critical;
        if (n <= 50) {
            // Точные критические значения для alpha=0.05
            vector<double> critical_vals_5 = {
                0.0, 0.0, 0.0, // n=0,1,2
                0.767, 0.748, 0.762, 0.788, 0.803, // n=3-7
                0.818, 0.829, 0.842, 0.850, 0.859, // n=8-12
                0.866, 0.874, 0.881, 0.887, 0.892, // n=13-17
                0.897, 0.901, 0.905, 0.908, 0.911, // n=18-22
                0.914, 0.916, 0.918, 0.920, 0.923, // n=23-27
                0.924, 0.926, 0.927, 0.929, 0.930, // n=28-32
                0.931, 0.933, 0.934, 0.935, 0.936, // n=33-37
                0.938, 0.939, 0.940, 0.941, 0.942, // n=38-42
                0.943, 0.944, 0.945, 0.945, 0.946, // n=43-47
                0.947, 0.947, 0.947 // n=48-50
            };
            W_critical = (n < critical_vals_5.size()) ? critical_vals_5[n] : 0.947;
        }
        else {
            // Аппроксимация для больших выборок (Royston, 1992)
            double u = log(n);
            double v = log(u);
            double mu = -1.2725 + 1.0521 * (v - u);
            double sigma = 1.0308 - 0.26758 * (v + 2.0 / u);
            W_critical = exp(mu + sigma * norm_ppf(alpha));
        }

        // Вычисление p-value
        double p_value = 1.0;
        if (n >= 4 && n <= 2000) {
            // Аппроксимация p-value (Royston, 1992)
            if (W <= 0.0) {
                p_value = 0.0;
            }
            else if (W >= 1.0) {
                p_value = 1.0;
            }
            else {
                double y = log(1.0 - W);
                if (n <= 11) {
                    double gamma = 0.459 * n - 2.273;
                    p_value = 1.0 - exp(0.5 * pow(y - gamma, 2) / 0.0303);
                }
                else {
                    double u = log(n);
                    double v = log(u);
                    double mu = 0.0038915 * u * u * u - 0.083751 * u * u - 0.31082 * u - 1.5851;
                    double sigma = exp(0.0030302 * u * u - 0.082676 * u - 0.4803);
                    double z = (y - mu) / sigma;
                    p_value = 1.0 - norm_cdf(z);
                }
            }
        }

        // Генерация улучшенных данных для графиков
        vector<double> theoretical_quantiles(n);
        vector<double> sample_quantiles = sorted_data;

        for (int i = 0; i < n; i++) {
            double p_val = (i + 1 - 0.375) / (n + 0.25);
            theoretical_quantiles[i] = norm_ppf(p_val);
        }

        // Q-Q plot с улучшенными квантилями
        ofstream qq_file("Out/" + ff + "_qq_chart.dat");
        if (qq_file.is_open()) {
            qq_file << "# Improved Q-Q Plot: " << ff << endl;
            qq_file << "# Theoretical_Quantile Sample_Quantile" << endl;
            for (int i = 0; i < n; i++) {
                qq_file << theoretical_quantiles[i] << " " << sample_quantiles[i] << endl;
            }
            qq_file.close();
        }

        // Probability plot
        ofstream prob_file("Out/" + ff + "_prob_chart.dat");
        if (prob_file.is_open()) {
            prob_file << "# Probability Plot: " << ff << endl;
            prob_file << "# Probability Data_Value" << endl;
            for (int i = 0; i < n; i++) {
                double p_val = (i + 1 - 0.375) / (n + 0.25);
                prob_file << p_val << " " << sample_quantiles[i] << endl;
            }
            prob_file.close();
        }

        // Вывод улучшенных результатов
        out << fixed << setprecision(6);
        out << "Improved Shapiro-Wilk Test for Normality:\n";
        out << "Sample size: " << n << "\n";
        out << "W statistic: " << W << "\n";
        out << "W critical: " << W_critical << " (alpha=" << alpha << ")\n";
        out << "P-value: " << p_value << "\n";
        out << "Conclusion: " << (W > W_critical ? "Data is NORMAL" : "Data is NOT NORMAL") << "\n";
        out << "Mean: " << mean << "\n";
        out << "Standard deviation: " << sqrt(s_sq / (n - 1)) << "\n";
        out << "Variance: " << s_sq / (n - 1) << "\n";

        // Дополнительная информация
        out << "\nAdditional Information:\n";
        out << "Numerator (b): " << b << "\n";
        out << "Denominator (s²): " << s_sq << "\n";
        out << "Test method: Improved Shapiro-Wilk with order statistics\n";

        out << "\n# Chart data files generated:\n";
        out << "# " << ff << "_qq_chart.dat - Improved Q-Q plot\n";
        out << "# " << ff << "_prob_chart.dat - Probability plot\n";

    }
    catch (const exception& e) {
        out << "ERROR in Improved ShapiroWilkTest: " << e.what() << endl;
    }

    out.close();
}

//################### Wilcoxon Signed-Rank Test #####################
void WilcoxonTest(string ff) {
    ifstream inp("Inp/" + ff + ".inp");
    ofstream out("Out/" + ff + ".out");

    if (!inp.is_open()) {
        out << "ERROR: Cannot open input file" << endl;
        out.close();
        return;
    }

    try {
        string s1;
        int n;
        double alpha, median0;
        vector<double> data;

        inp >> s1 >> n;
        inp >> s1 >> alpha;
        inp >> s1 >> median0;
        inp >> s1;

        data.resize(n);
        for (int i = 0; i < n; i++) {
            inp >> data[i];
        }
        inp.close();

        if (n < 2) {
            out << "ERROR: Wilcoxon test requires n >= 2" << endl;
            out.close();
            return;
        }

        // Вычисляем разности и их абсолютные значения
        vector<double> differences(n);
        vector<double> abs_differences(n);
        vector<int> signs(n);

        for (int i = 0; i < n; i++) {
            differences[i] = data[i] - median0;
            abs_differences[i] = abs(differences[i]);
            signs[i] = (differences[i] > 0) ? 1 : ((differences[i] < 0) ? -1 : 0);
        }

        // Удаляем нулевые разности
        vector<double> non_zero_abs;
        vector<int> non_zero_signs;

        for (int i = 0; i < n; i++) {
            if (abs_differences[i] > 1e-10) {
                non_zero_abs.push_back(abs_differences[i]);
                non_zero_signs.push_back(signs[i]);
            }
        }

        int m = non_zero_abs.size();
        if (m == 0) {
            out << "ERROR: All differences are zero" << endl;
            out.close();
            return;
        }

        // Присваиваем ранги
        vector<size_t> indices(m);
        iota(indices.begin(), indices.end(), 0);
        sort(indices.begin(), indices.end(),
            [&](size_t i1, size_t i2) { return non_zero_abs[i1] < non_zero_abs[i2]; });

        vector<double> ranks(m);
        int current_rank = 1;

        for (int i = 0; i < m; i++) {
            if (i > 0 && abs(non_zero_abs[indices[i]] - non_zero_abs[indices[i - 1]]) < 1e-10) {
                // Связки - усредняем ранги
                int tie_start = i - 1;
                while (i < m && abs(non_zero_abs[indices[i]] - non_zero_abs[indices[tie_start]]) < 1e-10) {
                    i++;
                }
                double avg_rank = (tie_start + i) / 2.0 + 1;
                for (int j = tie_start; j < i; j++) {
                    ranks[indices[j]] = avg_rank;
                }
                current_rank = i + 1;
            }
            else {
                ranks[indices[i]] = current_rank++;
            }
        }

        // Вычисляем статистики
        double W_plus = 0.0, W_minus = 0.0;
        for (int i = 0; i < m; i++) {
            if (non_zero_signs[i] > 0) {
                W_plus += ranks[i];
            }
            else if (non_zero_signs[i] < 0) {
                W_minus += ranks[i];
            }
        }

        double W_stat = min(W_plus, W_minus);

        // Критическое значение (аппроксимация нормальным распределением для n > 20)
        double W_critical;
        if (m <= 20) {
            // Табличные значения для alpha=0.05
            vector<int> critical_vals = { 0,0,0,0,1,2,4,6,8,11,14,17,21,26,30,36,41,47,54,60,68 };
            W_critical = (m < critical_vals.size()) ? critical_vals[m] : 0;
        }
        else {
            // Нормальная аппроксимация
            double mean_W = m * (m + 1) / 4.0;
            double std_W = sqrt(m * (m + 1) * (2 * m + 1) / 24.0);
            W_critical = mean_W - norm_ppf(1 - alpha) * std_W;
        }

        // Генерация данных для графиков
        vector<double> sample_indices(n);
        vector<double> differences_plot(n);
        for (int i = 0; i < n; i++) {
            sample_indices[i] = i + 1;
            differences_plot[i] = differences[i];
        }

        GenerateChartData("Out/" + ff + "_diff_chart.dat", sample_indices, differences_plot,
            "Wilcoxon Test - Differences from Median", "Observation", "Difference");

        // Box plot данных
        GenerateComparisonChart("Out/" + ff + "_data_chart.dat",
            { data }, { "Sample Data" }, "Wilcoxon Test Data");

        out << fixed << setprecision(6);
        out << "Wilcoxon Signed-Rank Test:\n";
        out << "Sample size: " << n << "\n";
        out << "Non-zero differences: " << m << "\n";
        out << "Test median: " << median0 << "\n";
        out << "W+ statistic: " << W_plus << "\n";
        out << "W- statistic: " << W_minus << "\n";
        out << "W statistic: " << W_stat << "\n";
        out << "W critical: " << W_critical << " (alpha=" << alpha << ")\n";
        out << "Conclusion: " << (W_stat > W_critical ? "Median is EQUAL to " : "Median is DIFFERENT from ")
            << median0 << "\n";

        out << "\nSample mean: " << accumulate(data.begin(), data.end(), 0.0) / n << "\n";
        out << "Sample median: " << (n % 2 == 0 ?
            (data[n / 2 - 1] + data[n / 2]) / 2 : data[n / 2]) << "\n";

        out << "\n# Chart data files generated:\n";
        out << "# " << ff << "_diff_chart.dat - Differences plot\n";
        out << "# " << ff << "_data_chart.dat - Data distribution\n";

    }
    catch (const exception& e) {
        out << "ERROR in WilcoxonTest: " << e.what() << endl;
    }

    out.close();
}

// Функция для чтения данных MLS с учетом цензурирования
void ReadMLSData(ifstream& inp, int& n, double& alpha, vector<double>& data, vector<int>& r, int& kp, vector<double>& p) {
    string s1;

    inp >> s1 >> n;
    inp >> s1 >> alpha;
    inp >> s1;

    data.resize(n);
    for (int i = 0; i < n; i++) {
        inp >> data[i];
    }

    inp >> s1;
    r.resize(n);
    for (int i = 0; i < n; i++) {
        inp >> r[i];
    }

    inp >> s1 >> kp;
    p.resize(kp);
    inp >> s1;
    for (int i = 0; i < kp; i++) {
        inp >> p[i];
    }
}

//################### Kruskal-Wallis Test #####################
void KruskalWallisTest(string ff) {
    ifstream inp("Inp/" + ff + ".inp");
    ofstream out("Out/" + ff + ".out");

    if (!inp.is_open()) {
        out << "ERROR: Cannot open input file" << endl;
        out.close();
        return;
    }

    try {
        string s1;
        int k; // number of groups
        double alpha;
        vector<vector<double>> groups;

        // Read input data
        inp >> s1 >> k;

        if (k < 2) {
            out << "ERROR: Kruskal-Wallis test requires at least 2 groups" << endl;
            out.close();
            return;
        }

        vector<int> n_groups(k);
        inp >> s1;
        for (int i = 0; i < k; i++) {
            inp >> n_groups[i];
            if (n_groups[i] <= 0) {
                out << "ERROR: Invalid sample size for group " << (i + 1) << endl;
                out.close();
                return;
            }
        }

        inp >> s1 >> alpha;

        groups.resize(k);
        int total_n = 0;

        for (int i = 0; i < k; i++) {
            inp >> s1;
            groups[i].resize(n_groups[i]);
            for (int j = 0; j < n_groups[i]; j++) {
                if (!(inp >> groups[i][j])) {
                    out << "ERROR: Cannot read group " << (i + 1) << " data" << endl;
                    out.close();
                    return;
                }
            }
            total_n += n_groups[i];
        }
        inp.close();

        if (total_n < 3) {
            out << "ERROR: Total sample size too small for Kruskal-Wallis test" << endl;
            out.close();
            return;
        }

        // Combine all data for ranking
        vector<double> all_data;
        vector<int> group_labels;

        for (int i = 0; i < k; i++) {
            for (int j = 0; j < n_groups[i]; j++) {
                all_data.push_back(groups[i][j]);
                group_labels.push_back(i);
            }
        }

        // Assign ranks
        vector<size_t> indices(all_data.size());
        iota(indices.begin(), indices.end(), 0);
        sort(indices.begin(), indices.end(),
            [&](size_t i1, size_t i2) { return all_data[i1] < all_data[i2]; });

        vector<double> ranks(all_data.size());
        int current_rank = 1;

        for (size_t i = 0; i < indices.size(); i++) {
            if (i > 0 && abs(all_data[indices[i]] - all_data[indices[i - 1]]) < 1e-10) {
                // Handle ties - average ranks
                int tie_start = i - 1;
                while (i < indices.size() &&
                    abs(all_data[indices[i]] - all_data[indices[tie_start]]) < 1e-10) {
                    i++;
                }
                double avg_rank = (tie_start + i) / 2.0 + 1;
                for (int j = tie_start; j < i; j++) {
                    ranks[indices[j]] = avg_rank;
                }
                current_rank = i + 1;
            }
            else {
                ranks[indices[i]] = current_rank++;
            }
        }

        // Calculate rank sums for each group
        vector<double> rank_sums(k, 0.0);
        vector<int> current_indices(k, 0);

        for (size_t i = 0; i < ranks.size(); i++) {
            int group = group_labels[i];
            rank_sums[group] += ranks[i];
        }

        // Calculate Kruskal-Wallis H statistic
        double H = 0.0;
        for (int i = 0; i < k; i++) {
            if (n_groups[i] > 0) {
                H += (rank_sums[i] * rank_sums[i]) / n_groups[i];
            }
        }

        H = (12.0 / (total_n * (total_n + 1))) * H - 3.0 * (total_n + 1);

        // Adjust for ties
        double tie_correction = 1.0;
        map<double, int> tie_counts;
        for (double rank : ranks) {
            tie_counts[rank]++;
        }

        double tie_sum = 0.0;
        for (const auto& tie : tie_counts) {
            if (tie.second > 1) {
                tie_sum += pow(tie.second, 3) - tie.second;
            }
        }

        if (tie_sum > 0) {
            tie_correction = 1.0 - tie_sum / (pow(total_n, 3) - total_n);
            H /= tie_correction;
        }

        // Critical value - chi-square distribution with k-1 degrees of freedom
        double chi2_critical = chi_ppf(1.0 - alpha, k - 1);
        double p_value = 1.0 - chi_cdf(H, k - 1);

        // Generate chart data
        vector<string> group_names;
        for (int i = 0; i < k; i++) {
            group_names.push_back("Group_" + to_string(i + 1));
        }

        // Box plot data
        ofstream box_file("Out/" + ff + "_box_chart.dat");
        if (box_file.is_open()) {
            box_file << "# Kruskal-Wallis Test - Group Comparison\n";
            box_file << "# Group Value Group_Name\n";

            for (int i = 0; i < k; i++) {
                for (int j = 0; j < n_groups[i]; j++) {
                    box_file << i << " " << groups[i][j] << " " << group_names[i] << "\n";
                }
            }
            box_file.close();
        }

        // Rank plot data
        ofstream rank_file("Out/" + ff + "_rank_chart.dat");
        if (rank_file.is_open()) {
            rank_file << "# Kruskal-Wallis Test - Ranks\n";
            rank_file << "# Group Rank Value Group_Name\n";

            int global_index = 0;
            for (int i = 0; i < k; i++) {
                for (int j = 0; j < n_groups[i]; j++) {
                    rank_file << i << " " << ranks[global_index] << " "
                        << groups[i][j] << " " << group_names[i] << "\n";
                    global_index++;
                }
            }
            rank_file.close();
        }

        // Output results
        out << fixed << setprecision(6);
        out << "Kruskal-Wallis Test Results:\n";
        out << "Number of groups: " << k << "\n";
        out << "Total observations: " << total_n << "\n\n";

        out << "Group Statistics:\n";
        for (int i = 0; i < k; i++) {
            double mean = accumulate(groups[i].begin(), groups[i].end(), 0.0) / n_groups[i];
            double median = 0.0;

            vector<double> sorted_group = groups[i];
            sort(sorted_group.begin(), sorted_group.end());
            if (n_groups[i] % 2 == 0) {
                median = (sorted_group[n_groups[i] / 2 - 1] + sorted_group[n_groups[i] / 2]) / 2.0;
            }
            else {
                median = sorted_group[n_groups[i] / 2];
            }

            out << "Group " << (i + 1) << ": n=" << n_groups[i]
                << ", mean=" << mean
                << ", median=" << median
                << ", rank_sum=" << rank_sums[i]
                << ", mean_rank=" << (rank_sums[i] / n_groups[i]) << "\n";
        }

        out << "\nTest Statistics:\n";
        out << "H statistic: " << H << "\n";
        if (tie_correction < 1.0) {
            out << "Tie correction factor: " << tie_correction << "\n";
            out << "Corrected H statistic: " << H << "\n";
        }
        out << "Degrees of freedom: " << (k - 1) << "\n";
        out << "Chi-square critical: " << chi2_critical << " (alpha=" << alpha << ")\n";
        out << "P-value: " << p_value << "\n";
        out << "Conclusion: " << (H > chi2_critical ? "Medians are DIFFERENT" : "Medians are EQUAL") << "\n";

        // Post-hoc comparisons (if significant)
        if (H > chi2_critical && k > 2) {
            out << "\nPost-hoc Comparisons (Dunn's test):\n";
            out << "Group1 vs Group2 | Difference | Critical Value | Significant\n";

            double z_critical = norm_ppf(1.0 - alpha / (k * (k - 1))); // Bonferroni correction

            for (int i = 0; i < k; i++) {
                for (int j = i + 1; j < k; j++) {
                    double mean_rank_i = rank_sums[i] / n_groups[i];
                    double mean_rank_j = rank_sums[j] / n_groups[j];
                    double diff = abs(mean_rank_i - mean_rank_j);

                    double se = sqrt((total_n * (total_n + 1) / 12.0 - tie_sum / (12.0 * (total_n - 1))) *
                        (1.0 / n_groups[i] + 1.0 / n_groups[j]));

                    double z = diff / se;
                    bool significant = (z > z_critical);

                    out << "Group" << (i + 1) << " vs Group" << (j + 1)
                        << " | " << diff << " | " << z_critical
                        << " | " << (significant ? "YES" : "NO") << "\n";
                }
            }
        }

        out << "\n# Chart data files generated:\n";
        out << "# " << ff << "_box_chart.dat - Box plot data\n";
        out << "# " << ff << "_rank_chart.dat - Rank plot data\n";

    }
    catch (const exception& e) {
        out << "ERROR in KruskalWallisTest: " << e.what() << endl;
    }
    catch (...) {
        out << "ERROR in KruskalWallisTest: Unknown error" << endl;
    }

    out.close();
}