#include "BankWindow.h"

#include "../core/Bank.h"
#include "../models/SavingsAcc.h"
#include "../services/FileService.h"
#include "../services/InputValidator.h"
#include "../utils/TimeUtils.h"

#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace {
constexpr int IdLoginEmail = 1001;
constexpr int IdLoginPassword = 1002;
constexpr int IdLoginButton = 1003;
constexpr int IdRegisterButton = 1004;
constexpr int IdRegFirstName = 1005;
constexpr int IdRegLastName = 1006;
constexpr int IdRegBirthNumber = 1007;
constexpr int IdRegAddress = 1008;
constexpr int IdRegPhone = 1009;
constexpr int IdRegEmail = 1010;
constexpr int IdRegPassword = 1011;
constexpr int IdLoginStatus = 1012;
constexpr int IdShowLoginButton = 1013;
constexpr int IdShowRegisterButton = 1014;
constexpr int IdBackButton = 1015;

constexpr int IdClientList = 2001;
constexpr int IdAccountList = 2002;
constexpr int IdHistory = 2003;
constexpr int IdInfo = 2004;
constexpr int IdInitialBalanceEdit = 2005;
constexpr int IdInterestEdit = 2006;
constexpr int IdAdminAmountEdit = 2007;
constexpr int IdAddCheckingButton = 2008;
constexpr int IdAddSavingsButton = 2009;
constexpr int IdFreezeButton = 2010;
constexpr int IdUnfreezeButton = 2011;
constexpr int IdDeleteAccountButton = 2012;
constexpr int IdDepositButton = 2013;
constexpr int IdWithdrawButton = 2014;
constexpr int IdApplyInterestButton = 2015;
constexpr int IdSaveButton = 2016;
constexpr int IdLogoutButton = 2017;
constexpr int IdStatus = 2018;

constexpr int IdUserAccountList = 3001;
constexpr int IdUserToEdit = 3002;
constexpr int IdUserAmountEdit = 3003;
constexpr int IdUserTransferButton = 3004;
constexpr int IdUserRefreshButton = 3005;
constexpr int IdUserLogoutButton = 3006;

Bank bank;
Client* currentClient = nullptr;

HWND mainWindow = nullptr;
HFONT guiFont = nullptr;
std::vector<HWND> controls; //když se mažou mažou se všchny při přechodu na jina okna

HWND loginEmailEdit = nullptr;
HWND loginPasswordEdit = nullptr;
HWND regFirstNameEdit = nullptr;
HWND regLastNameEdit = nullptr;
HWND regBirthNumberEdit = nullptr;
HWND regAddressEdit = nullptr;
HWND regPhoneEdit = nullptr;
HWND regEmailEdit = nullptr;
HWND regPasswordEdit = nullptr;
HWND clientList = nullptr;
HWND accountList = nullptr;
HWND userAccountList = nullptr;
HWND historyEdit = nullptr;
HWND infoLabel = nullptr;
HWND statusLabel = nullptr;
HWND initialBalanceEdit = nullptr;
HWND interestEdit = nullptr;
HWND adminAmountEdit = nullptr;
HWND userToEdit = nullptr;
HWND userAmountEdit = nullptr;

const char* dataFile = "accounts.txt";

std::string getText(HWND window) {
    const int length = GetWindowTextLengthA(window);
    std::string text(length + 1, '\0');
    GetWindowTextA(window, text.data(), length + 1);
    text.resize(length);
    return text;
}

void setText(HWND window, const std::string& text) {
    if (window) {
        SetWindowTextA(window, text.c_str());
    }
}

bool parseDouble(HWND window, double& value) {
    try {
        value = std::stod(getText(window));
        return true;
    } catch (...) {
        return false;
    }
}

bool parseInt(HWND window, int& value) {
    try {
        value = std::stoi(getText(window));
        return true;
    } catch (...) {
        return false;
    }
}

std::string formatMoney(double value) {
    std::ostringstream out;
    out << std::fixed << std::setprecision(2) << value;
    return out.str();
}

std::string transactionTypeToText(TransactionType type) {
    switch (type) {
        case TransactionType::Deposit:
            return "Deposit";
        case TransactionType::Withdraw:
            return "Withdraw";
        case TransactionType::Transfer:
            return "Transfer";
    }

    return "Unknown";
}

void applyFont(HWND window) {
    if (window && guiFont) {
        SendMessageA(window, WM_SETFONT, reinterpret_cast<WPARAM>(guiFont), TRUE);
    }
}

HWND addControl(
    const char* className,
    const char* text,
    DWORD style,
    int id,
    int x,
    int y,
    int width,
    int height,
    DWORD exStyle = WS_EX_CLIENTEDGE
) {
    HWND control = CreateWindowExA(
        exStyle,
        className,
        text,
        style | WS_CHILD | WS_VISIBLE,
        x,
        y,
        width,
        height,
        mainWindow,
        reinterpret_cast<HMENU>(static_cast<INT_PTR>(id)),
        GetModuleHandleA(nullptr),
        nullptr
    );
    applyFont(control);
    controls.push_back(control);
    return control;
}

HWND addLabel(const char* text, int x, int y, int width, int height, int id = -1) {
    return addControl("STATIC", text, WS_CHILD | WS_VISIBLE, id, x, y, width, height, 0);
}

HWND addEdit(const char* text, int id, int x, int y, int width, int height, DWORD extraStyle = 0) {
    return addControl("EDIT", text, ES_AUTOHSCROLL | extraStyle, id, x, y, width, height);
}

HWND addButton(const char* text, int id, int x, int y, int width, int height) {
    return addControl("BUTTON", text, BS_PUSHBUTTON, id, x, y, width, height, 0);
}

void clearControls() {
    for (HWND control : controls) {
        DestroyWindow(control);
    }
    controls.clear();

    loginEmailEdit = nullptr;
    loginPasswordEdit = nullptr;
    regFirstNameEdit = nullptr;
    regLastNameEdit = nullptr;
    regBirthNumberEdit = nullptr;
    regAddressEdit = nullptr;
    regPhoneEdit = nullptr;
    regEmailEdit = nullptr;
    regPasswordEdit = nullptr;
    clientList = nullptr;
    accountList = nullptr;
    userAccountList = nullptr;
    historyEdit = nullptr;
    infoLabel = nullptr;
    statusLabel = nullptr;
    initialBalanceEdit = nullptr;
    interestEdit = nullptr;
    adminAmountEdit = nullptr;
    userToEdit = nullptr;
    userAmountEdit = nullptr;
}

void setStatus(const std::string& message) {
    setText(statusLabel, message);
}

void saveAll() {
    FileService::saveBank(bank, dataFile);
}

void loadInitialData() {
    FileService::loadBank(bank, dataFile);
    bank.ensureDefaultAdmin();
    saveAll();
}

std::string buildHistoryText(Account* account) {
    if (!account) return "";

    std::ostringstream out;
    for (const auto& transaction : account->getTransactions()) {
        out << "#" << transaction.getId()
            << " " << transactionTypeToText(transaction.getType())
            << " " << formatMoney(transaction.getAmount());

        if (transaction.getOtherAccId() != -1) {
            out << " | other account: " << transaction.getOtherAccId();
        }

        out << " | " << TimeUtils::formatTime(transaction.getTimestamp()) << "\r\n";
    }

    if (account->getTransactions().empty()) {
        out << "No transactions yet.\r\n";
    }

    return out.str();
}

void showStartPanel();
void showLoginForm();
void showRegisterForm();
void showAdminPanel();
void showUserPanel();

Client* selectedAdminClient() {
    if (!clientList) return nullptr;

    const int selected = static_cast<int>(SendMessageA(clientList, LB_GETCURSEL, 0, 0));
    if (selected == LB_ERR) return nullptr;

    const int clientId = static_cast<int>(SendMessageA(clientList, LB_GETITEMDATA, selected, 0));
    return bank.findClientById(clientId);
}

Account* selectedAccountFromList(HWND list) {
    if (!list) return nullptr;

    const int selected = static_cast<int>(SendMessageA(list, LB_GETCURSEL, 0, 0));
    if (selected == LB_ERR) return nullptr;

    const int accountId = static_cast<int>(SendMessageA(list, LB_GETITEMDATA, selected, 0));
    return bank.findAccountById(accountId);
}

Account* selectedAdminAccount() {
    return selectedAccountFromList(accountList);
}

Account* selectedUserAccount() {
    return selectedAccountFromList(userAccountList);
}

void refreshAdminAccounts() {
    SendMessageA(accountList, LB_RESETCONTENT, 0, 0);

    Client* client = selectedAdminClient();
    if (!client) {
        setText(infoLabel, "No client selected.");
        setText(historyEdit, "");
        return;
    }

    for (int accountId : client->getAccountIds()) {
        Account* account = bank.findAccountById(accountId);
        if (!account) continue;

        std::ostringstream row;
        row << account->getId()
            << " | " << account->getType()
            << " | " << formatMoney(account->getBalance())
            << " | " << (account->isFrozen() ? "FROZEN" : "active");

        const int index = static_cast<int>(
            SendMessageA(accountList, LB_ADDSTRING, 0, reinterpret_cast<LPARAM>(row.str().c_str()))
        );
        SendMessageA(accountList, LB_SETITEMDATA, index, account->getId());
    }

    if (!client->getAccountIds().empty()) {
        SendMessageA(accountList, LB_SETCURSEL, 0, 0);
    }
}

void refreshAdminInfo() {
    Client* client = selectedAdminClient();
    Account* account = selectedAdminAccount();

    if (!client) {
        setText(infoLabel, "No client selected.");
        setText(historyEdit, "");
        return;
    }

    std::ostringstream info;
    info << "Client: " << client->getId()
         << " | " << client->getFirstName() << " " << client->getLastName()
         << " | birth: " << client->getBirthNumber()
         << " | phone: " << client->getPhone()
         << " | email: " << client->getEmail()
         << " | role: " << client->getRole();

    if (account) {
        info << "\r\nAccount: " << account->getId()
             << " | " << account->getType()
             << " | balance: " << formatMoney(account->getBalance())
             << " | " << (account->isFrozen() ? "FROZEN" : "active");
        setText(historyEdit, buildHistoryText(account));
    } else {
        info << "\r\nNo account selected.";
        setText(historyEdit, "");
    }

    setText(infoLabel, info.str());
}

void refreshAdminClients() {
    SendMessageA(clientList, LB_RESETCONTENT, 0, 0);

    for (const auto& client : bank.getClients()) {
        std::ostringstream row;
        row << client.getId()
            << " | " << client.getFirstName() << " " << client.getLastName()
            << " | " << client.getEmail()
            << " | accounts: " << client.getAccountIds().size();

        const int index = static_cast<int>(
            SendMessageA(clientList, LB_ADDSTRING, 0, reinterpret_cast<LPARAM>(row.str().c_str()))
        );
        SendMessageA(clientList, LB_SETITEMDATA, index, client.getId());
    }

    if (!bank.getClients().empty()) {
        SendMessageA(clientList, LB_SETCURSEL, 0, 0);
    }

    refreshAdminAccounts();
    refreshAdminInfo();
}

void login() {
    currentClient = bank.authenticateClient(getText(loginEmailEdit), getText(loginPasswordEdit));
    if (!currentClient) {
        setStatus("Login failed.");
        return;
    }

    if (currentClient->isAdmin()) {
        showAdminPanel();
    } else {
        showUserPanel();
    }
}

void registerClient() {
    const std::string firstName = getText(regFirstNameEdit);
    const std::string lastName = getText(regLastNameEdit);
    const std::string birthNumber = getText(regBirthNumberEdit);
    const std::string address = getText(regAddressEdit);
    const std::string phone = getText(regPhoneEdit);
    const std::string email = getText(regEmailEdit);
    const std::string password = getText(regPasswordEdit);

    if (!InputValidator::isValidName(firstName) || !InputValidator::isValidName(lastName)) {
        setStatus("Registration failed: name must have 2-50 letters.");
        return;
    }

    if (!InputValidator::isValidBirthNumber(birthNumber)) {
        setStatus("Registration failed: birth number must be YYMMDD/XXXX and divisible by 11.");
        return;
    }

    if (!InputValidator::isValidAddress(address)) {
        setStatus("Registration failed: address must have 5-80 valid characters.");
        return;
    }

    if (!InputValidator::isValidPhone(phone)) {
        setStatus("Registration failed: phone format is 123 456 789 or +420 123 456 789.");
        return;
    }

    if (!InputValidator::isValidEmail(email)) {
        setStatus("Registration failed: invalid email format.");
        return;
    }

    if (!InputValidator::isValidPassword(password)) {
        setStatus("Registration failed: password must have at least 6 characters.");
        return;
    }

    Client* client = bank.registerClient(
        firstName,
        lastName,
        birthNumber,
        address,
        phone,
        email,
        password
    );

    if (!client) {
        setStatus("Registration failed: email is already registered.");
        return;
    }

    bank.createCheckingAccountForClient(client->getId(), 0.0);
    saveAll();
    setStatus("Client registered. Login with email and password.");
}

void addCheckingAccount() {
    Client* client = selectedAdminClient();
    double initialBalance = 0.0;
    if (!client || !parseDouble(initialBalanceEdit, initialBalance)) {
        setStatus("Select client and enter valid initial balance.");
        return;
    }

    bank.createCheckingAccountForClient(client->getId(), initialBalance);
    saveAll();
    refreshAdminClients();
    setStatus("Checking account created for client.");
}

void addSavingsAccount() {
    Client* client = selectedAdminClient();
    double initialBalance = 0.0;
    double interestRate = 0.0;
    if (!client || !parseDouble(initialBalanceEdit, initialBalance) || !parseDouble(interestEdit, interestRate)) {
        setStatus("Select client and enter valid balance/interest.");
        return;
    }

    bank.createSavingsAccountForClient(client->getId(), initialBalance, interestRate);
    saveAll();
    refreshAdminClients();
    setStatus("Savings account created for client.");
}

void setSelectedFrozen(bool frozen) {
    Account* account = selectedAdminAccount();
    if (!account) {
        setStatus("Select client account first.");
        return;
    }

    bank.setAccountFrozen(account->getId(), frozen);
    saveAll();
    refreshAdminClients();
    setStatus(frozen ? "Account frozen." : "Account unfrozen.");
}

void deleteSelectedAccount() {
    Client* client = selectedAdminClient();
    Account* account = selectedAdminAccount();
    if (!client || !account) {
        setStatus("Select client account first.");
        return;
    }

    const int result = MessageBoxA(
        mainWindow,
        "Delete selected client account? This cannot be undone.",
        "Confirm delete",
        MB_YESNO | MB_ICONWARNING
    );
    if (result != IDYES) return;

    if (!bank.deleteClientAccount(client->getId(), account->getId())) {
        setStatus("Delete failed.");
        return;
    }

    saveAll();
    refreshAdminClients();
    setStatus("Client account deleted.");
}

void adjustSelectedAccount(bool deposit) {
    Account* account = selectedAdminAccount();
    double amount = 0.0;
    if (!account || !parseDouble(adminAmountEdit, amount)) {
        setStatus("Select account and enter valid amount.");
        return;
    }

    const bool ok = deposit
        ? bank.depositToAccount(account->getId(), amount)
        : bank.withdrawFromAccount(account->getId(), amount);

    if (!ok) {
        setStatus("Money operation failed. Check amount, balance, or frozen state.");
        return;
    }

    saveAll();
    refreshAdminClients();
    setStatus(deposit ? "Money added." : "Money removed.");
}

void applyInterestToSelected() {
    auto* savings = dynamic_cast<SavingsAccount*>(selectedAdminAccount());
    if (!savings) {
        setStatus("Select a savings account first.");
        return;
    }

    savings->applyInterest();
    saveAll();
    refreshAdminClients();
    setStatus("Interest applied.");
}

void refreshUserAccounts() {
    SendMessageA(userAccountList, LB_RESETCONTENT, 0, 0);

    if (!currentClient) return;

    for (int accountId : currentClient->getAccountIds()) {
        Account* account = bank.findAccountById(accountId);
        if (!account) continue;

        std::ostringstream row;
        row << account->getId()
            << " | " << account->getType()
            << " | " << formatMoney(account->getBalance())
            << " | " << (account->isFrozen() ? "FROZEN" : "active");

        const int index = static_cast<int>(
            SendMessageA(userAccountList, LB_ADDSTRING, 0, reinterpret_cast<LPARAM>(row.str().c_str()))
        );
        SendMessageA(userAccountList, LB_SETITEMDATA, index, account->getId());
    }

    if (!currentClient->getAccountIds().empty()) {
        SendMessageA(userAccountList, LB_SETCURSEL, 0, 0);
    }
}

void refreshUserPanel() {
    if (!currentClient) return;

    Account* account = selectedUserAccount();
    std::ostringstream info;
    info << "Logged in: " << currentClient->getFirstName() << " " << currentClient->getLastName()
         << " | email: " << currentClient->getEmail()
         << " | accounts: " << currentClient->getAccountIds().size();

    if (account) {
        info << "\r\nSelected account: " << account->getId()
             << " | " << account->getType()
             << " | balance: " << formatMoney(account->getBalance())
             << " | " << (account->isFrozen() ? "FROZEN" : "active");
        setText(historyEdit, buildHistoryText(account));
    } else {
        info << "\r\nNo account selected.";
        setText(historyEdit, "");
    }

    setText(infoLabel, info.str());
}

void userTransfer() {
    Account* account = selectedUserAccount();
    int toId = 0;
    double amount = 0.0;

    if (!account || !parseInt(userToEdit, toId) || !parseDouble(userAmountEdit, amount)) {
        setStatus("Transfer failed: select account and fill target/amount.");
        return;
    }

    if (!bank.transfer(account->getId(), toId, amount)) {
        setStatus("Transfer failed.");
        return;
    }

    saveAll();
    refreshUserAccounts();
    refreshUserPanel();
    setStatus("Transfer completed.");
}

void logout() {
    currentClient = nullptr;
    showStartPanel();
}

void showStartPanel() {
    clearControls();
    SetWindowTextA(mainWindow, "Bank system");

    addLabel("Bank system", 390, 150, 220, 34);
    addButton("Login", IdShowLoginButton, 390, 220, 180, 42);
    addButton("Register", IdShowRegisterButton, 390, 278, 180, 42);
    statusLabel = addLabel("Default admin: email admin, password admin", 310, 352, 380, 24, IdLoginStatus);
}

void showLoginForm() {
    clearControls();
    SetWindowTextA(mainWindow, "Bank system - login");

    addLabel("Login", 390, 130, 160, 28);
    addLabel("Email:", 330, 190, 90, 22);
    loginEmailEdit = addEdit("", IdLoginEmail, 430, 186, 230, 26);
    addLabel("Password:", 330, 230, 90, 22);
    loginPasswordEdit = addEdit("", IdLoginPassword, 430, 226, 230, 26, ES_PASSWORD);
    addButton("Login", IdLoginButton, 430, 276, 105, 32);
    addButton("Back", IdBackButton, 555, 276, 105, 32);
    statusLabel = addLabel("Default admin: email admin, password admin", 310, 340, 390, 24, IdLoginStatus);
}

void showRegisterForm() {
    clearControls();
    SetWindowTextA(mainWindow, "Bank system - register");

    addLabel("Register client", 390, 34, 180, 28);
    addLabel("First name:", 300, 82, 95, 22);
    regFirstNameEdit = addEdit("", IdRegFirstName, 410, 78, 250, 26);
    addLabel("Last name:", 300, 120, 95, 22);
    regLastNameEdit = addEdit("", IdRegLastName, 410, 116, 250, 26);
    addLabel("Birth no.:", 300, 158, 95, 22);
    regBirthNumberEdit = addEdit("", IdRegBirthNumber, 410, 154, 250, 26);
    addLabel("Address:", 300, 196, 95, 22);
    regAddressEdit = addEdit("", IdRegAddress, 410, 192, 250, 26);
    addLabel("Phone:", 300, 234, 95, 22);
    regPhoneEdit = addEdit("", IdRegPhone, 410, 230, 250, 26);
    addLabel("Email:", 300, 272, 95, 22);
    regEmailEdit = addEdit("", IdRegEmail, 410, 268, 250, 26);
    addLabel("Password:", 300, 310, 95, 22);
    regPasswordEdit = addEdit("", IdRegPassword, 410, 306, 250, 26, ES_PASSWORD);
    addButton("Register", IdRegisterButton, 410, 356, 115, 32);
    addButton("Back", IdBackButton, 545, 356, 115, 32);
    statusLabel = addLabel("Fill all fields.", 300, 420, 420, 24, IdLoginStatus);
}

void showAdminPanel() {
    clearControls();
    SetWindowTextA(mainWindow, "Bank system - admin clients");

    addLabel("Clients", 12, 10, 150, 22);
    clientList = addControl("LISTBOX", "", WS_VSCROLL | LBS_NOTIFY | LBS_HASSTRINGS, IdClientList, 12, 36, 330, 280);
    addLabel("Selected client's accounts", 360, 10, 220, 22);
    accountList = addControl("LISTBOX", "", WS_VSCROLL | LBS_NOTIFY | LBS_HASSTRINGS, IdAccountList, 360, 36, 260, 280);
    infoLabel = addControl("EDIT", "", ES_MULTILINE | ES_READONLY, IdInfo, 638, 36, 290, 86);
    historyEdit = addControl("EDIT", "", ES_MULTILINE | ES_AUTOVSCROLL | ES_READONLY | WS_VSCROLL, IdHistory, 638, 134, 290, 182);

    addLabel("Initial balance:", 12, 340, 105, 22);
    initialBalanceEdit = addEdit("0", IdInitialBalanceEdit, 120, 336, 95, 26);
    addLabel("Interest:", 230, 340, 65, 22);
    interestEdit = addEdit("0.05", IdInterestEdit, 295, 336, 80, 26);
    addButton("Add checking", IdAddCheckingButton, 390, 334, 115, 30);
    addButton("Add savings", IdAddSavingsButton, 515, 334, 115, 30);

    addButton("Freeze", IdFreezeButton, 12, 384, 85, 30);
    addButton("Unfreeze", IdUnfreezeButton, 107, 384, 90, 30);
    addButton("Delete account", IdDeleteAccountButton, 207, 384, 120, 30);
    addButton("Apply interest", IdApplyInterestButton, 337, 384, 115, 30);

    addLabel("Amount:", 12, 436, 70, 22);
    adminAmountEdit = addEdit("100", IdAdminAmountEdit, 82, 432, 110, 26);
    addButton("Add money", IdDepositButton, 207, 430, 105, 30);
    addButton("Remove money", IdWithdrawButton, 322, 430, 120, 30);
    addButton("Save", IdSaveButton, 462, 430, 80, 30);
    addButton("Logout", IdLogoutButton, 552, 430, 90, 30);

    statusLabel = addLabel("Ready.", 12, 500, 900, 24, IdStatus);
    refreshAdminClients();
}

void showUserPanel() {
    clearControls();
    SetWindowTextA(mainWindow, "Bank system - client");

    infoLabel = addControl("EDIT", "", ES_MULTILINE | ES_READONLY, IdInfo, 20, 20, 760, 62);
    userAccountList = addControl("LISTBOX", "", WS_VSCROLL | LBS_NOTIFY | LBS_HASSTRINGS, IdUserAccountList, 20, 100, 330, 260);
    historyEdit = addControl("EDIT", "", ES_MULTILINE | ES_AUTOVSCROLL | ES_READONLY | WS_VSCROLL, IdHistory, 370, 100, 410, 260);

    addLabel("Send selected account to:", 20, 390, 160, 22);
    userToEdit = addEdit("", IdUserToEdit, 185, 386, 130, 26);
    addLabel("Amount:", 335, 390, 60, 22);
    userAmountEdit = addEdit("100", IdUserAmountEdit, 395, 386, 100, 26);
    addButton("Transfer", IdUserTransferButton, 515, 384, 100, 30);
    addButton("Refresh", IdUserRefreshButton, 625, 384, 90, 30);
    addButton("Logout", IdUserLogoutButton, 725, 384, 85, 30);

    statusLabel = addLabel("Ready.", 20, 440, 760, 24, IdStatus);
    refreshUserAccounts();
    refreshUserPanel();
}

LRESULT CALLBACK windowProcedure(HWND window, UINT message, WPARAM wParam, LPARAM lParam) {
    switch (message) {
        case WM_CREATE:
            mainWindow = window;
            guiFont = static_cast<HFONT>(GetStockObject(DEFAULT_GUI_FONT));
            loadInitialData();
            showStartPanel();
            return 0;

        case WM_COMMAND:
            switch (LOWORD(wParam)) {
                case IdShowLoginButton:
                    showLoginForm();
                    return 0;
                case IdShowRegisterButton:
                    showRegisterForm();
                    return 0;
                case IdBackButton:
                    showStartPanel();
                    return 0;
                case IdLoginButton:
                    login();
                    return 0;
                case IdRegisterButton:
                    registerClient();
                    return 0;
                case IdClientList:
                    if (HIWORD(wParam) == LBN_SELCHANGE) {
                        refreshAdminAccounts();
                        refreshAdminInfo();
                    }
                    return 0;
                case IdAccountList:
                    if (HIWORD(wParam) == LBN_SELCHANGE) {
                        refreshAdminInfo();
                    }
                    return 0;
                case IdUserAccountList:
                    if (HIWORD(wParam) == LBN_SELCHANGE) {
                        refreshUserPanel();
                    }
                    return 0;
                case IdAddCheckingButton:
                    addCheckingAccount();
                    return 0;
                case IdAddSavingsButton:
                    addSavingsAccount();
                    return 0;
                case IdFreezeButton:
                    setSelectedFrozen(true);
                    return 0;
                case IdUnfreezeButton:
                    setSelectedFrozen(false);
                    return 0;
                case IdDeleteAccountButton:
                    deleteSelectedAccount();
                    return 0;
                case IdDepositButton:
                    adjustSelectedAccount(true);
                    return 0;
                case IdWithdrawButton:
                    adjustSelectedAccount(false);
                    return 0;
                case IdApplyInterestButton:
                    applyInterestToSelected();
                    return 0;
                case IdSaveButton:
                    saveAll();
                    setStatus("Saved.");
                    return 0;
                case IdLogoutButton:
                case IdUserLogoutButton:
                    logout();
                    return 0;
                case IdUserTransferButton:
                    userTransfer();
                    return 0;
                case IdUserRefreshButton:
                    refreshUserAccounts();
                    refreshUserPanel();
                    return 0;
            }
            break;

        case WM_CLOSE:
            saveAll();
            DestroyWindow(window);
            return 0;

        case WM_DESTROY:
            clearControls();
            PostQuitMessage(0);
            return 0;
    }

    return DefWindowProcA(window, message, wParam, lParam);
}
}

int runBankWindow(HINSTANCE instance, int showCommand) {
    const char className[] = "BankSystemWindowClass";

    WNDCLASSA windowClass = {};
    windowClass.lpfnWndProc = windowProcedure;
    windowClass.hInstance = instance;
    windowClass.lpszClassName = className;
    windowClass.hCursor = LoadCursor(nullptr, IDC_ARROW);
    windowClass.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_WINDOW + 1);

    if (!RegisterClassA(&windowClass)) {
        MessageBoxA(nullptr, "Cannot register window class.", "Bank system", MB_ICONERROR);
        return 1;
    }

    HWND window = CreateWindowExA(
        0,
        className,
        "Bank system",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT,
        CW_USEDEFAULT,
        980,
        620,
        nullptr,
        nullptr,
        instance,
        nullptr
    );

    if (!window) {
        MessageBoxA(nullptr, "Cannot create main window.", "Bank system", MB_ICONERROR);
        return 1;
    }

    ShowWindow(window, showCommand);
    UpdateWindow(window);

    MSG message = {};
    while (GetMessageA(&message, nullptr, 0, 0) > 0) {
        TranslateMessage(&message);
        DispatchMessageA(&message);
    }

    return static_cast<int>(message.wParam);
}
