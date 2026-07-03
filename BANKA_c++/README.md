# BankSystem

## Spuštění projektu

- BANKA_c++/build/bank.exe
- neexistuje-li cesta -> otevrit cmd v adrese .../BANKA_c++ -> "cmake --build build --config Debug"

## Struktura projektu

Projekt je rozdeleny podle rolí jednotlivych casti.

### `main.cpp`

Vstupni bod aplikace. Obsahuje `WinMain`, ktery spusti graficke okno pres funkci `runBankWindow`.

### `gui/`

Obsahuje graficke rozhrani aplikace.

- `BankWindow.h`, `BankWindow.cpp`
- vytvari okna, tlacitka, textova pole a seznamy
- pouziva Windows API typy jako `HWND`, `HINSTANCE`, `HFONT`, `WPARAM`, `LPARAM`
- pracuje s globalnim objektem `Bank bank`

### `core/`

Obsahuje hlavni bankovni logiku.

- hlavni class: `Bank`
- spravuje klienty a ucty
- pouziva `std::vector<Client>` pro klienty
- pouziva `std::vector<std::unique_ptr<Account>>` pro ucty
- resi registraci, prihlaseni, prevody, vklady a vybery

### `models/`

Obsahuje hlavni datove classy projektu.

- `Client` - klient banky, obsahuje jmeno, email, heslo, roli a seznam ID uctu
- `Account` - zakladni class pro ucet, obsahuje ID, zustatek, stav zmrazeni a transakce
- `CheckingAccount` - bezny ucet, dedi z `Account`
- `SavingsAccount` - sporici ucet, dedi z `Account` a ma urok
- `Transaction` - jedna transakce na uctu

Pouzivane datove typy:

- `int` - ID klienta, uctu nebo transakce
- `double` - penize a urok
- `bool` - stav typu aktivni/zmrazeny
- `std::string` - textove udaje
- `std::vector` - seznamy hodnot a objektu
- `std::time_t` - cas transakce

### `services/`

Obsahuje pomocne sluzby.

- `FileService` - uklada a nacita data ze souboru `accounts.txt`
- `InputValidator` - kontroluje vstupy od uzivatele, napriklad email, telefon nebo heslo

Pouzivane knihovny:

- `<fstream>` - prace se soubory
- `<sstream>` - rozdelovani a skladani textu
- `<regex>` - validace vstupu pomoci regularnich vyrazu

### `utils/`

Obsahuje pomocne nastroje.

- `TimeUtils` - prevadi cas transakce na citelny text
- `IdGenerator` - generuje nova ID

### Zakladni tok programu

1. `main.cpp` spusti GUI.
2. `BankWindow.cpp` vytvori okno a ovladaci prvky.
3. Uzivatel provede akci v GUI.
4. GUI zavola metodu classy `Bank`.
5. `Bank` pracuje s objekty `Client`, `Account` a `Transaction`.
6. `FileService` ulozi nebo nacte data.

## `<windows.h>`

```cpp
HWND createAppButton(HWND parent, HINSTANCE instance) {
    return CreateWindowExA(
        0,
        "BUTTON",
        "Login",
        WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
        20,
        20,
        120,
        32,
        parent,
        reinterpret_cast<HMENU>(1001),
        instance,
        nullptr
    );
}
```

## `<string>`

```cpp
std::string getClientFullName(const Client& client) {
    return client.getFirstName() + " " + client.getLastName();
}
```

## `<vector>`

```cpp
bool hasAccountId(const std::vector<int>& accountIds, int accountId) {
    for (int id : accountIds) {
        if (id == accountId) {
            return true;
        }
    }

    return false;
}
```

## `<memory>`

```cpp
std::unique_ptr<Account> createCheckingAccount(int id, double balance) {
    return std::make_unique<CheckingAccount>(id, balance);
}
```

## `<iostream>`

```cpp
void printInvalidLine(const std::string& line) {
    std::cerr << "Skipping invalid line: " << line << std::endl;
}
```

## `<fstream>`

```cpp
bool canOpenFile(const std::string& filename) {
    std::ifstream file(filename);
    return file.is_open();
}
```

## `<sstream>`

```cpp
std::vector<std::string> splitLine(const std::string& line, char delimiter) {
    std::vector<std::string> parts;
    std::stringstream stream(line);
    std::string part;

    while (std::getline(stream, part, delimiter)) {
        parts.push_back(part);
    }

    return parts;
}
```

## `<iomanip>`

```cpp
std::string formatMoney(double value) {
    std::ostringstream output;
    output << std::fixed << std::setprecision(2) << value;
    return output.str();
}
```

## `<regex>`

```cpp
bool isValidEmail(const std::string& email) {
    static const std::regex pattern("^[A-Za-z0-9._%+-]+@[A-Za-z0-9.-]+\\.[A-Za-z]{2,}$");
    return std::regex_match(email, pattern);
}
```

## `<algorithm>`

```cpp
void removeAccountId(std::vector<int>& accountIds, int accountId) {
    accountIds.erase(
        std::remove(accountIds.begin(), accountIds.end(), accountId),
        accountIds.end()
    );
}
```

## `<ctime>`

```cpp
std::string formatTime(std::time_t timestamp) {
    std::tm* timeInfo = std::localtime(&timestamp);
    std::stringstream stream;
    stream << std::put_time(timeInfo, "%d.%m.%Y %H:%M:%S");
    return stream.str();
}
```

# Potecnialní zlepšní

## účty

- procházet od 'x' do 'y' kontrolovat jestli jsou volna (lepsi pro pripad že se nějakej učet smaže)
- mazaní transakcí (při smazaní uctu, projít transakce skontrolovat jestli korepondující účet existuje, jestli ne tak smazat)

## db
- přehlednějsí ukládání, méně redudence (klietni 1-n ucty, ucty m(2)-n transakce)