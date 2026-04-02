#include "mainwindow.h"
#include <cmath> // Для pow

void MainWindow::OnButtonClick(wxCommandEvent & event)
{
    double val1, val2;

    // Безопасное получение чисел (вернет false, если в поле не число)
    if (!Entry_I->GetValue().ToDouble(&val1) || !Entry_II->GetValue().ToDouble(&val2)) {
        ans->SetValue(wxString::FromUTF8("Введите числа!"));
        return;
    }

    wxString op = combo_box->GetValue();
    double res = 0;

    try {
        if (op == "+") {
            res = val1 + val2;
        } else if (op == "-") {
            res = val1 - val2;
        } else if (op == "*") {
            res = val1 * val2;
        } else if (op == "/") {
            if (val2 == 0) throw std::runtime_error("Div zero");
            res = val1 / val2;
        } else if (op == "^") {
            res = std::pow(val1, val2);
        } else {
            ans->SetValue(wxString::FromUTF8("Выберите операцию"));
            return;
        }

        // Выводим результат (%.4f — 4 знака после запятой)
        ans->SetValue(wxString::Format("%.4f", res));
    }
    catch (...) {
        ans->SetValue(wxString::FromUTF8("Ошибка!"));
    }
}

MainWindow::MainWindow(const wxString& title, int width, int height)
  : wxFrame(NULL, wxID_ANY, title, wxDefaultPosition, wxSize(width, height))
{
    // Формируем список операций
    wxArrayString strings;
    strings.Add("+");
    strings.Add("-");
    strings.Add("*");
    strings.Add("/");
    strings.Add("^");

    Centre();
    panel_ans = new wxPanel(this, wxID_ANY);

    // Статичный текст (Результат)
    Result_is = new wxTextCtrl(panel_ans, wxID_ANY, wxString::FromUTF8("Результат:"),
                               wxPoint(5, 30), wxSize(100, 25), wxTE_READONLY | wxNO_BORDER);

    // Поля ввода и вывода
    ans = new wxTextCtrl(panel_ans, wxID_ANY, "", wxPoint(110, 30), wxSize(215, 25), wxTE_READONLY);
    Entry_I = new wxTextCtrl(panel_ans, wxID_ANY, "", wxPoint(5, 5), wxSize(75, 25));
    Entry_II = new wxTextCtrl(panel_ans, wxID_ANY, "", wxPoint(165, 5), wxSize(75, 25));

    get_ans_button = new wxButton(panel_ans, wxID_ANY, "=", wxPoint(245, 5), wxSize(80, 25));

    // Выпадающий список (wxCB_READONLY запрещает ручной ввод текста)
    combo_box = new wxComboBox(panel_ans, wxID_ANY, "", wxPoint(85, 5),
                               wxSize(75, 25), strings, wxCB_READONLY);

    get_ans_button->Bind(wxEVT_BUTTON, &MainWindow::OnButtonClick, this);
}