#pragma execution_character_set("utf-8")
#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <Windows.h>

using namespace std;

enum ZodiacSign
{
    Aries, Taurus, Gemini, Cancer, Leo, Virgo,
    Libra, Scorpio, Sagittarius, Capricorn, Aquarius, Pisces
};

string zodiacNames[] =
{
    "Aries","Taurus","Gemini","Cancer","Leo","Virgo",
    "Libra","Scorpio","Sagittarius","Capricorn","Aquarius","Pisces"
};

struct Zodiac
{
    char name[50];
    ZodiacSign sign;
    int birth[3];
};

void InputRecord(Zodiac& z)
{
    cin.ignore();
    cout << "Прізвище та ім'я: ";
    cin.getline(z.name, 50);

    int s;
    cout << "Знак зодіаку (0-Aries ... 11-Pisces): ";
    cin >> s;
    if (s < 0 || s > 11) s = 0;
    z.sign = (ZodiacSign)s;

    cout << "День народження (день місяць рік): ";
    cin >> z.birth[0] >> z.birth[1] >> z.birth[2];
}

void CreateFile(const char* fname)
{
    ofstream fout(fname, ios::binary);
    if (!fout) {
        cout << "Помилка створення файлу!\n";
        return;
    }

    int n;
    cout << "Введіть кількість людей: ";
    cin >> n;

    Zodiac z;
    for (int i = 0; i < n; i++)
    {
        cout << "\nЛюдина № " << i + 1 << endl;
        InputRecord(z);
        fout.write((char*)&z, sizeof(Zodiac));
    }
    fout.close();
    cout << "Дані успішно збережено у файл.\n";
}

void AppendFile(const char* fname)
{
    ofstream fout(fname, ios::binary | ios::app);
    if (!fout) {
        cout << "Помилка відкриття файлу!\n";
        return;
    }

    int n;
    cout << "Скільки людей додати? ";
    cin >> n;

    Zodiac z;
    for (int i = 0; i < n; i++)
    {
        cout << "\nНова людина № " << i + 1 << endl;
        InputRecord(z);
        fout.write((char*)&z, sizeof(Zodiac));
    }
    fout.close();
    cout << "Дані успішно додано.\n";
}

void PrintFile(const char* fname)
{
    ifstream fin(fname, ios::binary);
    if (!fin) {
        cout << "Помилка відкриття файлу!\n";
        return;
    }

    cout << "\n=================================================\n";
    cout << "| №  | Ім'я             | Знак        | Дата      |\n";
    cout << "-------------------------------------------------\n";

    Zodiac z;
    int i = 0;
    while (fin.read((char*)&z, sizeof(Zodiac)))
    {
        cout << "| " << setw(2) << right << i + 1 << " ";
        cout << "| " << setw(16) << left << z.name;
        cout << "| " << setw(12) << left << zodiacNames[z.sign];
        cout << "| "
            << right << setfill('0') << setw(2) << z.birth[0] << "."
            << setw(2) << z.birth[1] << "."
            << setfill(' ') << setw(4) << left << z.birth[2] << " |\n";
        i++;
    }
    cout << "=================================================\n";
    fin.close();
}

Zodiac fRead(fstream& f, int i)
{
    Zodiac x;
    f.seekg(i * sizeof(Zodiac), ios::beg);
    f.read((char*)&x, sizeof(Zodiac));
    return x;
}

void fWrite(fstream& f, int i, const Zodiac& x)
{
    f.seekp(i * sizeof(Zodiac), ios::beg);
    f.write((char*)&x, sizeof(Zodiac));
}

void fChange(fstream& f, int i, int j)
{
    Zodiac x = fRead(f, i);
    Zodiac y = fRead(f, j);
    fWrite(f, i, y);
    fWrite(f, j, x);
}

void SortFile(const char* fname)
{
    fstream f(fname, ios::binary | ios::in | ios::out);
    if (!f) {
        cout << "Файл не знайдено або помилка доступу!\n";
        return;
    }

    f.seekg(0, ios::end);
    long fileSize = f.tellg();
    int n = fileSize / sizeof(Zodiac);

    for (int i = 0; i < n - 1; i++)
    {
        for (int j = 0; j < n - i - 1; j++)
        {
            Zodiac a = fRead(f, j);
            Zodiac b = fRead(f, j + 1);

            if (a.sign > b.sign)
            {
                fChange(f, j, j + 1);
            }
        }
    }

    f.close();
    cout << "\nФайл відсортовано фізично.\n";
}

void SearchByMonth(const char* fname)
{
    ifstream fin(fname, ios::binary);
    if (!fin) {
        cout << "Файл не знайдено!\n";
        return;
    }

    int month;
    cout << "Введіть номер місяця (1-12): ";
    cin >> month;

    Zodiac z;
    bool found = false;

    cout << "\nЛюди, народжені в цьому місяці:\n";
    while (fin.read((char*)&z, sizeof(Zodiac)))
    {
        if (z.birth[1] == month)
        {
            cout << z.name << " (" << zodiacNames[z.sign] << ") "
                << setfill('0') << setw(2) << right << z.birth[0] << "."
                << setw(2) << z.birth[1] << "."
                << setfill(' ') << z.birth[2] << endl;
            found = true;
        }
    }

    if (!found) cout << "Відповідні записи відсутні.\n";
    fin.close();
}

int main()
{
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    char filename[100];
    cout << "Введіть ім'я файлу (наприклад, data.dat): ";
    cin >> filename;

    int choice;
    do
    {
        cout << "\nМеню файлу: " << filename << "\n";
        cout << "1 - Створити новий файл і ввести дані\n";
        cout << "2 - Додати дані до існуючого файлу\n";
        cout << "3 - Вивести вміст файлу\n";
        cout << "4 - Фізичне сортування (за знаком зодіаку)\n";
        cout << "5 - Пошук за місяцем народження\n";
        cout << "0 - Вихід\n";
        cout << "Ваш вибір: ";
        cin >> choice;

        switch (choice)
        {
        case 1: CreateFile(filename); break;
        case 2: AppendFile(filename); break;
        case 3: PrintFile(filename); break;
        case 4: SortFile(filename); break;
        case 5: SearchByMonth(filename); break;
        case 0: break;
        default: cout << "Неправильний вибір!\n";
        }
    } while (choice != 0);

    return 0;
}