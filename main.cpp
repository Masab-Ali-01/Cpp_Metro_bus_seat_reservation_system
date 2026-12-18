#include <SFML/Graphics.hpp>
#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <cstdlib>
#include <stdexcept>
#include <ctime>
//#include <iomanip>

using namespace std;

// load texture buttons globally
sf::Texture tealTex, tealSmallTex, redTex, redSmallTex;

const int screenWidth = 800;
const int screenHeight = 600;

const string USER_FILE = "users.txt";
const string ADMIN_FILE = "admin.txt";
const string ROUTES_FILE = "routes.txt";
const string SEATS_FILE = "seats.txt";
const string BOOKINGS_FILE = "bookings.txt";

int currentUserId = 0;
string currentUserName = "";

const int MAX_ROUTES  = 10;
const int ROWS = 10, COLS = 4;   // seat map: 10 rows, 4 seats per row
const int MAX_SHOW = 8;          // bookings shown on one page

//routes structure
struct Route{
    int id;
    string name, time, busNo;
    int seats, fare;
};
int selectedRouteId = 0;

//booking structure
struct Booking{
    int ticketNo, userId, routeId;
    string seatLabels;
    int seatCount, total;
    string status, date;
};

enum SCREEN { MAIN, REGISTRATION, LOGINUSER, PASSANGERMENUE, ADMINLOGIN,VIEWROUTES, SEATMAP, TICKET, MYBOOKINGS, ADMINMENU, ADMINROUTES, ROUTEFORM, ADMINREPORT, EXIT };

// main page structure
struct MainPage {
    sf::RectangleShape titleBox;
    sf::Text title;
    sf::RectangleShape registerPassengerButton, loginPassengerButton, adminLoginButton, exitButton;
    sf::Text registerPassengerText, loginPassengerText, adminLoginText, exitButtonText;
    sf::Texture busTexture;
    sf::Sprite busSprite, busSprite2;
};

// registration page structure
struct RegistrationPage {
    sf::RectangleShape titleBox;
    sf::Text Title;
    sf::RectangleShape nameField, userNameField, passwordField, registerButton, backButton;
    sf::Text nameFieldText, userNameFieldText, passwordFieldText, registerButtonText, backButtonText;
    string nameValue, userNameValue, passwordValue;
    sf::Text nameValueText, userNameValueText, passwordValueText;
    int activeField;
    sf::Text errorText;
};

// user Login page structure
struct UserLoginPage {
    sf::RectangleShape titleBox, successBox;
    sf::Text Title, sucessMessage;
    sf::RectangleShape userNameField, passwordField, loginButton, backButton;
    sf::Text userNameFieldText, passwordFieldText, loginButtonText, backButtonText;
    string userNameValue, passwordValue;
    sf::Text userNameValueText, passwordValueText;
    int activeField;
    sf::Text errorText;
};

// admin login page structure
struct AdminLoginPage {
    sf::RectangleShape titleBox;
    sf::Text Title;
    sf::RectangleShape passwordField, loginButton, backButton;
    sf::Text passwordFieldText, loginButtonText, backButtonText;
    string passwordValue;
    sf::Text passwordValueText;
    int activeField;
    sf::Text errorText;
};

// structure of passenger menu
struct PassengerMenuePage {
    sf::RectangleShape titleBox;
    sf::Text title, welcomeMessage;
    sf::RectangleShape viewRoutesButton, myBookingsButton, logoutButton;
    sf::Text viewRoutesText, myBookingsText, logoutText;
};

//view routes page structure
struct ViewRoutesPage{
    sf::RectangleShape titleBox, headerBox;
    sf::Text title, headers[6];
    sf::RectangleShape rowBox[MAX_ROUTES];
    sf::Text cells[MAX_ROUTES][6];
    sf::RectangleShape bookButton[MAX_ROUTES];
    sf::Text bookText[MAX_ROUTES];
    sf::RectangleShape backButton;
    sf::Text backButtonText, messageText;
    Route routes[MAX_ROUTES];
    int routeCount;
};

//seat map page structure
struct SeatMapPage{
    sf::RectangleShape titleBox;
    sf::Text title, routeInfo, reservedNote;
    sf::Text colLabel[COLS], rowLabel[ROWS];
    sf::RectangleShape seatBox[ROWS][COLS];
    sf::Text seatText[ROWS][COLS];
    sf::RectangleShape legendBox[3];
    sf::Text legendText[3];
    sf::RectangleShape studentButton, typeButton, confirmButton, backButton;
    sf::Text studentText, typeText, confirmText, backText;
    sf::Text fareInfo, freeInfo, selectedInfo, hintText, totalText, messageText;
    char seats[ROWS][COLS];
    bool selected[ROWS][COLS];
    int selectedCount;
    bool isStudent;
    int passengerType;
    Route route;
};

//ticket page structure
struct TicketPage{
    sf::RectangleShape titleBox, card;
    sf::Text title, line[9];
    sf::RectangleShape saveButton, backButton;
    sf::Text saveText, backText, messageText;
    string textLine[9];
    int ticketNo;
};

//bookings page structure (used by the passenger "My Bookings" and the admin "All Bookings")
struct BookingsPage{
    sf::RectangleShape titleBox, headerBox;
    sf::Text title, headers[6];
    sf::RectangleShape rowBox[MAX_SHOW];
    sf::Text cells[MAX_SHOW][6];
    sf::RectangleShape viewButton[MAX_SHOW], cancelButton[MAX_SHOW];
    sf::Text viewText[MAX_SHOW], cancelText[MAX_SHOW];
    sf::RectangleShape backButton;
    sf::Text backText, messageText;
    Booking list[MAX_SHOW];
    int count;
    bool adminMode;
};

//admin menu page structure
struct AdminMenuPage{
    sf::RectangleShape titleBox;
    sf::Text title;
    sf::RectangleShape routesButton, bookingsButton, reportButton, logoutButton;
    sf::Text routesText, bookingsText, reportText, logoutText;
};

//admin routes page structure (the routes table plus an Add button)
struct AdminRoutesPage{
    ViewRoutesPage table;
    sf::RectangleShape addButton;
    sf::Text addText;
};

//route form page structure (add or edit a route)
struct RouteFormPage{
    sf::RectangleShape titleBox;
    sf::Text title, errorText;
    sf::RectangleShape fieldBox[4];
    sf::Text label[4], valueText[4];
    string value[4];
    sf::RectangleShape saveButton, backButton;
    sf::Text saveText, backText;
    int activeField;
    Route route;
    bool isNew;
};

//revenue report page structure
struct ReportPage{
    sf::RectangleShape titleBox, headerBox;
    sf::Text title, headers[5];
    sf::RectangleShape rowBox[MAX_ROUTES + 1];
    sf::Text cells[MAX_ROUTES + 1][5];
    sf::RectangleShape backButton;
    sf::Text backText, messageText;
    int rowCount;
};

// functions that are written later but used earlier
void openSeatPage(SeatMapPage &p, const Route &r);
void openBookingsPage(BookingsPage &p, bool adminMode, sf::Font &font);

// success message
void displaySucessLogin(UserLoginPage &p, string message) {
    p.successBox.setSize(sf::Vector2f(screenWidth, 50));
    p.successBox.setFillColor(sf::Color(0x80ED99ff));
    float y = screenHeight - p.successBox.getLocalBounds().height;
    p.successBox.setPosition(0, y);

    p.sucessMessage.setString(message);
    p.sucessMessage.setFillColor(sf::Color(0x0D1B2Aff));
    float x = (screenWidth - (p.sucessMessage.getLocalBounds().width)) / 2;
    p.sucessMessage.setPosition(x, screenHeight - 40);
}

// Change bus position to animate it
void changeBusPosition(MainPage &mainpage) {
    float x = mainpage.busSprite.getPosition().x;
    if (!(x < -(mainpage.busSprite.getLocalBounds().width))) {
        x -= 4;
    } else {
        x = screenWidth;
    }
    float x2 = mainpage.busSprite2.getPosition().x;
    if (!(x2 > screenWidth + mainpage.busSprite2.getLocalBounds().width)) {
        x2 += 4;
    } else {
        x2 = 0;
    }
    mainpage.busSprite.setPosition(x, 100.0f);
    mainpage.busSprite2.setPosition(x2, 520.0f);
}

// set text to center of a standard top-left origin box (e.g. titleBox)
void setTextCenterButton(sf::Text &text, const sf::RectangleShape &button) {
    sf::FloatRect tb = text.getLocalBounds();
    sf::Vector2f pos = button.getPosition();
    sf::Vector2f size = button.getSize();

    float x = pos.x + (size.x - tb.width) / 2 - tb.left;
    float y = pos.y + (size.y - tb.height) / 2 - tb.top;
    text.setPosition(x, y);
}

// set up the title bar of a page
void setupTitleBar(sf::RectangleShape &box, sf::Text &title, sf::Font &font, string text) {
    box.setSize(sf::Vector2f(screenWidth, 50.0f));
    box.setFillColor(sf::Color(0x09193Eff));
    box.setPosition(0, 0);
    title.setFont(font);
    title.setString(text);
    title.setCharacterSize(25);
    title.setFillColor(sf::Color::White);
    setTextCenterButton(title, box);
}

// setup buttons with center origin so scaling animates outward from the center
void setupButton(sf::RectangleShape &btn, sf::Text &text, sf::Font &font, string label, float x, float y, float width = 250, const sf::Texture *img = &tealTex){
    if (width < 250) {
        if (img == &redTex)
            img = &redSmallTex;
        else if (img == &tealTex)
            img = &tealSmallTex;
    }

    float height = 50.0f;
    btn.setSize(sf::Vector2f(width, height));
    btn.setOrigin(width / 2.0f, height / 2.0f);
    btn.setPosition(x + width / 2.0f, y + height / 2.0f);
    btn.setTexture(img);
    btn.setFillColor(sf::Color::White);

    text.setFont(font);
    text.setString(label);
    text.setCharacterSize(22);
    text.setFillColor(sf::Color::White);

    sf::FloatRect tb = text.getLocalBounds();
    text.setOrigin(tb.left + tb.width / 2.0f, tb.top + tb.height / 2.0f);
    text.setPosition(btn.getPosition());
}

// smooth hover scale + tint animation for any button
void updateButtonHover(sf::RectangleShape &btn, sf::Text &text, sf::Vector2f mousePos) {
    bool isHovered = btn.getGlobalBounds().contains(mousePos);
    float targetScale = isHovered ? 1.07f : 1.0f;
    float currentScale = btn.getScale().x;

    // Smoothly interpolate toward target scale
    float nextScale = currentScale + (targetScale - currentScale) * 0.25f;
    btn.setScale(nextScale, nextScale);
    text.setScale(nextScale, nextScale);
}


// convert int to string
string intToString(int value) {
    ostringstream oss;
    oss << value;
    return oss.str();
}

// load the 10 x 4 seat map of a route from seats file (O = free, X = booked)
void loadSeatMap(int routeId, char seats[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            seats[i][j] = 'O';
        }
    }
    ifstream file(SEATS_FILE);
    if (!file.is_open()) {
        return;
    }
    string line;
    while (getline(file, line)) {
        istringstream iss(line);
        string idText, pattern;
        getline(iss, idText, ',');
        getline(iss, pattern);
        if (atoi(idText.c_str()) == routeId && (int)pattern.size() == ROWS * COLS) {
            for (int i = 0; i < ROWS; i++) {
                for (int j = 0; j < COLS; j++) {
                    seats[i][j] = pattern[i * COLS + j];
                }
            }
            break;
        }
    }
    file.close();
}

// count booked seats of a route
int countBookedSeats(int routeId) {
    char seats[ROWS][COLS];
    loadSeatMap(routeId, seats);
    int count = 0;
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (seats[i][j] == 'X') {
                count++;
            }
        }
    }
    return count;
}

// load routes from file into array
void loadRoutes(Route routes[], int &count) {
    ifstream file(ROUTES_FILE);
    if (!file.is_open()) {
        throw runtime_error("Routes file cannot be opened");
    }
    count = 0;
    string line;
    while (getline(file, line) && count < MAX_ROUTES) {
        if (line == "") {
            continue;
        }
        istringstream iss(line);
        string idText, name, time, busNo, seatsText, fareText;
        getline(iss, idText, ',');
        getline(iss, name, ',');
        getline(iss, time, ',');
        getline(iss, busNo, ',');
        getline(iss, seatsText, ',');
        getline(iss, fareText, ',');

        routes[count].id = atoi(idText.c_str());
        routes[count].name = name;
        routes[count].time = time;
        routes[count].busNo = busNo;
        routes[count].seats = atoi(seatsText.c_str());
        routes[count].fare = atoi(fareText.c_str());
        count++;
    }
    file.close();
}

// x position of each table column
const float COL_X[6] = {30, 75, 330, 405, 480, 550};

// setup view routes page (called once)
void setupViewRoutesPage(ViewRoutesPage &p, sf::Font &font) {
    setupTitleBar(p.titleBox, p.title, font, "Available Routes");

    p.headerBox.setSize(sf::Vector2f(640, 30));
    p.headerBox.setFillColor(sf::Color(19, 137, 124));
    p.headerBox.setPosition(20, 90);

    string names[6] = {"ID", "Route", "Departs", "Bus", "Fare", "Free seats"};
    for (int i = 0; i < 6; i++) {
        p.headers[i].setFont(font);
        p.headers[i].setString(names[i]);
        p.headers[i].setCharacterSize(16);
        p.headers[i].setFillColor(sf::Color::White);
        p.headers[i].setPosition(COL_X[i], 95);
    }

    p.messageText.setFont(font);
    p.messageText.setCharacterSize(20);
    p.messageText.setFillColor(sf::Color(255, 90, 90));
    p.messageText.setString("");

    setupButton(p.backButton, p.backButtonText, font, "Back", 350, 520, 100, &redTex);
    p.routeCount = 0;
}

// load routes and fill the table rows (called each time the page opens)
void fillRoutesTable(ViewRoutesPage &p, sf::Font &font) {
    p.routeCount = 0;
    p.messageText.setString("");
    try {
        loadRoutes(p.routes, p.routeCount);
    }
    catch (const runtime_error &error) {
        p.messageText.setString(error.what());
    }
    if (p.routeCount == 0 && p.messageText.getString() == "") {
        p.messageText.setString("No routes available");
    }
    float mx = (screenWidth - p.messageText.getLocalBounds().width) / 2;
    p.messageText.setPosition(mx, 200);

    for (int i = 0; i < p.routeCount; i++) {
        float y = 125 + i * 38;

        p.rowBox[i].setSize(sf::Vector2f(640, 36));
        p.rowBox[i].setPosition(20, y);
        p.rowBox[i].setFillColor(i % 2 == 0 ? sf::Color(255, 255, 255, 235) : sf::Color(222, 234, 246, 235));

        int left = p.routes[i].seats - countBookedSeats(p.routes[i].id);
        string values[6] = {
            "R" + intToString(p.routes[i].id),
            p.routes[i].name,
            p.routes[i].time,
            p.routes[i].busNo,
            "Rs " + intToString(p.routes[i].fare),
            intToString(left) + " / " + intToString(p.routes[i].seats)
        };
        for (int j = 0; j < 6; j++) {
            p.cells[i][j].setFont(font);
            p.cells[i][j].setString(values[j]);
            p.cells[i][j].setCharacterSize(16);
            p.cells[i][j].setFillColor(sf::Color::Black);
            p.cells[i][j].setPosition(COL_X[j], y + 7);
        }

        p.bookButton[i].setSize(sf::Vector2f(100, 30));
        p.bookButton[i].setPosition(670, y + 3);
        p.bookButton[i].setFillColor(sf::Color(19, 137, 124));

        p.bookText[i].setFont(font);
        p.bookText[i].setString("Book");
        p.bookText[i].setCharacterSize(16);
        p.bookText[i].setFillColor(sf::Color::White);
        setTextCenterButton(p.bookText[i], p.bookButton[i]);
    }
}

// draw view routes page
void drawViewRoutesPage(sf::RenderWindow &window, ViewRoutesPage &p, sf::Vector2f mousePos) {
    updateButtonHover(p.backButton, p.backButtonText, mousePos);

    window.draw(p.titleBox);
    window.draw(p.title);
    window.draw(p.headerBox);
    for (int i = 0; i < 6; i++) {
        window.draw(p.headers[i]);
    }
    for (int i = 0; i < p.routeCount; i++) {
        bool hovered = p.bookButton[i].getGlobalBounds().contains(mousePos);
        p.bookButton[i].setFillColor(hovered ? sf::Color(40, 170, 155) : sf::Color(19, 137, 124));

        window.draw(p.rowBox[i]);
        for (int j = 0; j < 6; j++) {
            window.draw(p.cells[i][j]);
        }
        window.draw(p.bookButton[i]);
        window.draw(p.bookText[i]);
    }
    window.draw(p.messageText);
    window.draw(p.backButton);
    window.draw(p.backButtonText);
}

// handle view routes click
void handleViewRoutesClick(ViewRoutesPage &p, SeatMapPage &sp, float mx, float my, SCREEN &screen) {
    if (p.backButton.getGlobalBounds().contains(mx, my)) {
        screen = PASSANGERMENUE;
        return;
    }
    for (int i = 0; i < p.routeCount; i++) {
        if (p.bookButton[i].getGlobalBounds().contains(mx, my)) {
            selectedRouteId = p.routes[i].id;
            openSeatPage(sp, p.routes[i]);
            screen = SEATMAP;
            return;
        }
    }
}

// handle main page click
void handelMainPageClick(MainPage &p, float mx, float my, SCREEN &screen) {
    if (p.registerPassengerButton.getGlobalBounds().contains(mx, my)) {
        screen = REGISTRATION;
    } else if (p.loginPassengerButton.getGlobalBounds().contains(mx, my)) {
        screen = LOGINUSER;
    } else if (p.adminLoginButton.getGlobalBounds().contains(mx, my)) {
        screen = ADMINLOGIN;
    } else if (p.exitButton.getGlobalBounds().contains(mx, my)) {
        screen = EXIT;
    }
}

// setup structure of main page
void setupMainPage(MainPage &mainpage, sf::Font &font) {
    setupTitleBar(mainpage.titleBox, mainpage.title, font, "Online Metro Bus Seat Reservation System");

    mainpage.busTexture.loadFromFile("./bus.png");
    mainpage.busSprite.setTexture(mainpage.busTexture);
    mainpage.busSprite.setScale(0.3f, 0.3f);
    mainpage.busSprite.setPosition(screenWidth, 100.0f);

    mainpage.busSprite2.setTexture(mainpage.busTexture);
    mainpage.busSprite2.setScale(-0.3f, 0.3f);
    mainpage.busSprite2.setPosition(0, 520.0f);

    float XposButton = (screenWidth - 250.0f) / 2;
    setupButton(mainpage.registerPassengerButton, mainpage.registerPassengerText, font, "Register as passenger", XposButton, 200);
    setupButton(mainpage.loginPassengerButton, mainpage.loginPassengerText, font, "Login as passenger", XposButton, 280);
    setupButton(mainpage.adminLoginButton, mainpage.adminLoginText, font, "Admin Login", XposButton, 360);
    setupButton(mainpage.exitButton, mainpage.exitButtonText, font, "Exit", XposButton, 440);
}

// draw mainpage components
void drawMainPage(sf::RenderWindow &window, MainPage &mainpage, sf::Vector2f mousePos) {
    updateButtonHover(mainpage.registerPassengerButton, mainpage.registerPassengerText, mousePos);
    updateButtonHover(mainpage.loginPassengerButton, mainpage.loginPassengerText, mousePos);
    updateButtonHover(mainpage.adminLoginButton, mainpage.adminLoginText, mousePos);
    updateButtonHover(mainpage.exitButton, mainpage.exitButtonText, mousePos);

    window.draw(mainpage.titleBox);
    window.draw(mainpage.title);
    window.draw(mainpage.registerPassengerButton);
    window.draw(mainpage.registerPassengerText);
    window.draw(mainpage.loginPassengerButton);
    window.draw(mainpage.loginPassengerText);
    window.draw(mainpage.adminLoginButton);
    window.draw(mainpage.adminLoginText);
    window.draw(mainpage.exitButton);
    window.draw(mainpage.exitButtonText);
    changeBusPosition(mainpage);
    window.draw(mainpage.busSprite);
    window.draw(mainpage.busSprite2);
}

// create input fields
void createInputField(sf::RectangleShape &btn, sf::Text &text, sf::Font &font, const string label, float x, float y) {
    btn.setSize(sf::Vector2f(250, 50));
    btn.setFillColor(sf::Color::White);
    btn.setPosition(x, y);
    text.setPosition(x, y - text.getLocalBounds().height - text.getLocalBounds().top - 20);
    text.setFont(font);
    text.setString(label);
    text.setCharacterSize(15);
    text.setFillColor(sf::Color::White);
}

// display error
void displayError(RegistrationPage &p, string error) {
    p.errorText.setString(error);
    float x = (screenWidth - (p.errorText.getLocalBounds().width)) / 2;
    p.errorText.setPosition(x, 100);
}

// setup the text which appears as value in input boxes field
void setupValueText(sf::Text &text, sf::Font &font, sf::RectangleShape &field) {
    text.setFont(font);
    text.setString("");
    text.setCharacterSize(20);
    text.setFillColor(sf::Color::Black);
    text.setPosition(field.getPosition().x + 10, field.getPosition().y + 10);
}

// Check if username already exists
bool usernameExist(const string &username) {
    ifstream file(USER_FILE);
    if (!file.is_open()) {
        return false;
    }

    string line;
    while (getline(file, line)) {
        istringstream iss(line);
        string id, name, user;

        getline(iss, id, ',');
        getline(iss, name, ',');
        getline(iss, user, ',');

        if (user == username) {
            file.close();
            return true;
        }
    }
    file.close();
    return false;
}

// function to set the next user id
int getNextUserId() {
    ifstream file(USER_FILE);
    int maxId = 100;
    if (!file.is_open()) {
        return maxId + 1;
    }
    string line;

    while (getline(file, line)) {
        istringstream iss(line);
        string idText;
        getline(iss, idText, ',');
        int id = atoi(idText.c_str());
        maxId = (id > maxId) ? id : maxId;
    }

    file.close();
    return maxId + 1;
}

// Register user function which saves the user info
int registerUser(const string &name, const string &username, const string &password) {
    if (usernameExist(username)) {
        return false;
    }
    int id = getNextUserId();
    ofstream file(USER_FILE, ios::app);
    if (!file.is_open()) {
        throw runtime_error("File cannot be opened");
    }
    file << id << "," << name << "," << username << "," << password << endl;
    file.close();
    return true;
}

void handleRegistrationClick(RegistrationPage &p, UserLoginPage &loginPage, float mx, float my, SCREEN &screen) {
    if (p.nameField.getGlobalBounds().contains(mx, my)) {
        p.activeField = 0;
    } else if (p.userNameField.getGlobalBounds().contains(mx, my)) {
        p.activeField = 1;
    } else if (p.passwordField.getGlobalBounds().contains(mx, my)) {
        p.activeField = 2;
    } else if (p.registerButton.getGlobalBounds().contains(mx, my)) {
        if (p.nameValue == "" || p.userNameValue == "" || p.passwordValue == "") {
            displayError(p, "All fields are required");
        } else if (p.passwordValue.length() < 4) {
            displayError(p, "Password length must be greater than or equal to 4");
        } else {
            try {
                if (registerUser(p.nameValue, p.userNameValue, p.passwordValue)) {
                    displayError(p, "");
                    p.nameValue = "";
                    p.userNameValue = "";
                    p.passwordValue = "";
                    p.nameValueText.setString("");
                    p.userNameValueText.setString("");
                    p.passwordValueText.setString("");
                    displaySucessLogin(loginPage, "Registration successful");
                    screen = LOGINUSER;
                } else {
                    displayError(p, "User name already exist.");
                    p.userNameValue = "";
                    p.userNameValueText.setString("");
                }
            } catch (const runtime_error &error) {
                displayError(p, error.what());
            }
        }
    } else if (p.backButton.getGlobalBounds().contains(mx, my)) {
        screen = MAIN;
    } else {
        p.activeField = -1;
    }
}

void handleRegistrationText(RegistrationPage &p, unsigned int ch) {
    if (p.activeField < 0) {
        return;
    }

    string &s = (p.activeField == 0) ? p.nameValue : (p.activeField == 1) ? p.userNameValue : p.passwordValue;

    if (ch == 8) {
        if (!s.empty()) {
            s.pop_back();
        }
    } else if (ch >= 32 && ch < 127 && s.size() < 20) {
        if (p.activeField == 1 && ch == ' ') {
            return;
        }
        s += (char)ch;
    }

    p.nameValueText.setString(p.nameValue);
    p.userNameValueText.setString(p.userNameValue);
    p.passwordValueText.setString(string(p.passwordValue.size(), '*'));
}

void setupRegistrationPage(RegistrationPage &registrationPage, sf::Font &font) {
    setupTitleBar(registrationPage.titleBox, registrationPage.Title, font, "Register As a passenger");

    registrationPage.errorText.setFont(font);
    registrationPage.errorText.setString("");
    registrationPage.errorText.setCharacterSize(18);
    registrationPage.errorText.setFillColor(sf::Color(255, 90, 90));
    registrationPage.errorText.setPosition(0, 100);

    float XposButton = (screenWidth - 250.0f) / 2;
    createInputField(registrationPage.nameField, registrationPage.nameFieldText, font, "Name:", XposButton, 200);
    createInputField(registrationPage.userNameField, registrationPage.userNameFieldText, font, "Username(no spaces):", XposButton, 280);
    createInputField(registrationPage.passwordField, registrationPage.passwordFieldText, font, "Password( minimum 4 characters):", XposButton, 360);
    setupButton(registrationPage.registerButton, registrationPage.registerButtonText, font, "Register", XposButton, 440, 100);
    XposButton = XposButton + registrationPage.registerButton.getSize().x + 40;
    setupButton(registrationPage.backButton, registrationPage.backButtonText, font, "Back", XposButton, 440, 100, &redTex);

    setupValueText(registrationPage.nameValueText, font, registrationPage.nameField);
    setupValueText(registrationPage.userNameValueText, font, registrationPage.userNameField);
    setupValueText(registrationPage.passwordValueText, font, registrationPage.passwordField);
    registrationPage.activeField = -1;
}

void drawRegistrationPage(sf::RenderWindow &window, RegistrationPage &registrationPage, sf::Vector2f mousePos) {
    updateButtonHover(registrationPage.registerButton, registrationPage.registerButtonText, mousePos);
    updateButtonHover(registrationPage.backButton, registrationPage.backButtonText, mousePos);

    sf::RectangleShape *fields[3] = { &registrationPage.nameField,
                                      &registrationPage.userNameField,
                                      &registrationPage.passwordField };
    for (int i = 0; i < 3; i++) {
        fields[i]->setOutlineThickness(2);
        fields[i]->setOutlineColor(i == registrationPage.activeField ? sf::Color(50, 110, 180) : sf::Color(150, 150, 150));
    }

    window.draw(registrationPage.titleBox);
    window.draw(registrationPage.Title);

    window.draw(registrationPage.nameField);
    window.draw(registrationPage.nameFieldText);
    window.draw(registrationPage.nameValueText);

    window.draw(registrationPage.userNameField);
    window.draw(registrationPage.userNameFieldText);
    window.draw(registrationPage.userNameValueText);

    window.draw(registrationPage.passwordField);
    window.draw(registrationPage.passwordFieldText);
    window.draw(registrationPage.passwordValueText);

    window.draw(registrationPage.registerButton);
    window.draw(registrationPage.registerButtonText);
    window.draw(registrationPage.backButton);
    window.draw(registrationPage.backButtonText);

    window.draw(registrationPage.errorText);
}

void displayErrorLogin(UserLoginPage &p, string error) {
    p.errorText.setString(error);
    float x = (screenWidth - (p.errorText.getLocalBounds().width)) / 2;
    p.errorText.setPosition(x, 100);
}

int checkCredidentialsUser(string username, string password) {
    fstream file("users.txt");
    if (!file.is_open()) {
        return false;
    }
    string line;
    while (getline(file, line)) {
        istringstream iss(line);
        string id, name, user, pass;

        getline(iss, id, ',');
        getline(iss, name, ',');
        getline(iss, user, ',');
        getline(iss, pass, '\0');
        if (user == username && pass == password) {
            file.close();
            return atoi(id.c_str());
        }
    }
    file.close();
    return false;
}

int loginUser(const string username, const string password) {
    if (!usernameExist(username)) {
        return false;
    }
    return checkCredidentialsUser(username, password);
}

string getCurrentUserName(int userId) {
    ifstream file(USER_FILE);
    if (!file.is_open()) {
        throw runtime_error("Unable to open users file");
    }

    string line;
    while (getline(file, line)) {
        istringstream iss(line);
        string id, name, username, password;

        getline(iss, id, ',');
        getline(iss, name, ',');
        getline(iss, username, ',');
        getline(iss, password, ',');

        if (atoi(id.c_str()) == userId) {
            file.close();
            return name;
        }
    }

    file.close();
    return "";
}

void handleLoginClick(UserLoginPage &p, PassengerMenuePage &passengerPage, float mx, float my, SCREEN &screen) {
    if (p.userNameField.getGlobalBounds().contains(mx, my)) {
        p.activeField = 0;
    } else if (p.passwordField.getGlobalBounds().contains(mx, my)) {
        p.activeField = 1;
    } else if (p.loginButton.getGlobalBounds().contains(mx, my)) {
        if (p.userNameValue == "" || p.passwordValue == "") {
            displayErrorLogin(p, "All fields are required");
        } else if (p.passwordValue.length() < 4) {
            displayErrorLogin(p, "Password length must be greater than or equal to 4");
        } else {
            try {
                if (loginUser(p.userNameValue, p.passwordValue)) {
                    currentUserId = loginUser(p.userNameValue, p.passwordValue);
                    currentUserName = getCurrentUserName(currentUserId);
                    passengerPage.welcomeMessage.setString("Welcome, " + currentUserName);
                    displayErrorLogin(p, "");
                    p.userNameValue = "";
                    p.passwordValue = "";
                    p.userNameValueText.setString("");
                    p.passwordValueText.setString("");
                    screen = PASSANGERMENUE;
                } else {
                    displayErrorLogin(p, "Invalid credidentials!");
                    p.userNameValue = "";
                    p.userNameValueText.setString("");
                    p.passwordValue = "";
                    p.passwordValueText.setString("");
                }
            } catch (const runtime_error &error) {
                displayErrorLogin(p, error.what());
            }
        }
    } else if (p.backButton.getGlobalBounds().contains(mx, my)) {
        screen = MAIN;
    } else {
        p.activeField = -1;
    }
}

void handleLoginText(UserLoginPage &p, unsigned int ch) {
    if (p.activeField < 0) {
        return;
    }

    string &s = (p.activeField == 0) ? p.userNameValue : p.passwordValue;

    if (ch == 8) {
        if (!s.empty()) {
            s.pop_back();
        }
    } else if (ch >= 32 && ch < 127 && s.size() < 20) {
        if (p.activeField == 0 && ch == ' ') {
            return;
        }
        s += (char)ch;
    }

    p.userNameValueText.setString(p.userNameValue);
    p.passwordValueText.setString(string(p.passwordValue.size(), '*'));
}

void setupUserLoginPage(UserLoginPage &page, sf::Font &font) {
    setupTitleBar(page.titleBox, page.Title, font, "Login As a passenger");

    page.errorText.setFont(font);
    page.errorText.setString("");
    page.errorText.setCharacterSize(18);
    page.errorText.setFillColor(sf::Color(255, 90, 90));
    page.errorText.setPosition(0, 100);

    page.sucessMessage.setFont(font);
    page.sucessMessage.setString("");
    page.sucessMessage.setCharacterSize(25);
    page.sucessMessage.setFillColor(sf::Color::White);
    page.sucessMessage.setPosition(0, 0);

    float XposButton = (screenWidth - 250.0f) / 2;
    createInputField(page.userNameField, page.userNameFieldText, font, "User Name :", XposButton, 200);
    createInputField(page.passwordField, page.passwordFieldText, font, "Password :", XposButton, 280);
    setupButton(page.loginButton, page.loginButtonText, font, "Login", XposButton, 360, 100);
    XposButton = XposButton + page.loginButton.getSize().x + 40;
    setupButton(page.backButton, page.backButtonText, font, "Back", XposButton, 360, 100, &redTex);

    setupValueText(page.userNameValueText, font, page.userNameField);
    setupValueText(page.passwordValueText, font, page.passwordField);
    page.activeField = -1;
}

void drawUserLoginPage(sf::RenderWindow &window, UserLoginPage &page, sf::Vector2f mousePos) {
    updateButtonHover(page.loginButton, page.loginButtonText, mousePos);
    updateButtonHover(page.backButton, page.backButtonText, mousePos);

    sf::RectangleShape *fields[2] = { &page.userNameField,
                                      &page.passwordField };
    for (int i = 0; i < 2; i++) {
        fields[i]->setOutlineThickness(4);
        fields[i]->setOutlineColor(i == page.activeField ? sf::Color(50, 110, 180) : sf::Color(150, 150, 150));
    }

    window.draw(page.titleBox);
    window.draw(page.Title);

    window.draw(page.userNameField);
    window.draw(page.userNameFieldText);
    window.draw(page.userNameValueText);

    window.draw(page.passwordField);
    window.draw(page.passwordFieldText);
    window.draw(page.passwordValueText);

    window.draw(page.loginButton);
    window.draw(page.loginButtonText);
    window.draw(page.backButton);
    window.draw(page.backButtonText);

    window.draw(page.errorText);
    window.draw(page.successBox);
    window.draw(page.sucessMessage);
}

void displayErrorAdmin(AdminLoginPage &p, string error) {
    p.errorText.setString(error);
    float x = (screenWidth - (p.errorText.getLocalBounds().width)) / 2;
    p.errorText.setPosition(x, 100);
}

int checkCredidentialsAdmin(string password) {
    fstream file("admin.txt");
    if (!file.is_open()) {
        return false;
    }
    string line;
    while (getline(file, line)) {
        istringstream iss(line);
        string pass;

        getline(iss, pass, '\0');
        if (pass == password) {
            file.close();
            return true;
        }
    }
    file.close();
    return false;
}

void handleAdminLoginClick(AdminLoginPage &p, float mx, float my, SCREEN &screen) {
    if (p.passwordField.getGlobalBounds().contains(mx, my)) {
        p.activeField = 0;
    } else if (p.loginButton.getGlobalBounds().contains(mx, my)) {
        if (p.passwordValue == "") {
            displayErrorAdmin(p, "Please Input Password!");
        } else if (p.passwordValue.length() < 4) {
            displayErrorAdmin(p, "Password length must be greater than or equal to 4");
        } else {
            try {
                if (checkCredidentialsAdmin(p.passwordValue)) {
                    displayErrorAdmin(p, "");
                    p.passwordValue = "";
                    p.passwordValueText.setString("");
                    screen = ADMINMENU;
                } else {
                    displayErrorAdmin(p, "Invalid credidentials!");
                    p.passwordValue = "";
                    p.passwordValueText.setString("");
                }
            } catch (const runtime_error &error) {
                displayErrorAdmin(p, error.what());
            }
        }
    } else if (p.backButton.getGlobalBounds().contains(mx, my)) {
        screen = MAIN;
    } else {
        p.activeField = -1;
    }
}

void handleAdminLoginText(AdminLoginPage &p, unsigned int ch) {
    if (p.activeField < 0) {
        return;
    }

    string &s = p.passwordValue;

    if (ch == 8) {
        if (!s.empty()) {
            s.pop_back();
        }
    } else if (ch >= 32 && ch < 127 && s.size() < 20) {
        if (p.activeField == 0 && ch == ' ') {
            return;
        }
        s += (char)ch;
    }
    p.passwordValueText.setString(string(p.passwordValue.size(), '*'));
}

void setupAdminLoginPage(AdminLoginPage &page, sf::Font &font) {
    setupTitleBar(page.titleBox, page.Title, font, "Login As a Admin");

    page.errorText.setFont(font);
    page.errorText.setString("");
    page.errorText.setCharacterSize(18);
    page.errorText.setFillColor(sf::Color(255, 90, 90));
    page.errorText.setPosition(0, 100);

    float XposButton = (screenWidth - 250.0f) / 2;
    createInputField(page.passwordField, page.passwordFieldText, font, "Password :", XposButton, 280);
    setupButton(page.loginButton, page.loginButtonText, font, "Login", XposButton, 360, 100);
    XposButton = XposButton + page.loginButton.getSize().x + 40;
    setupButton(page.backButton, page.backButtonText, font, "Back", XposButton, 360, 100, &redTex);

    setupValueText(page.passwordValueText, font, page.passwordField);
    page.activeField = -1;
}

void drawAdminLoginPage(sf::RenderWindow &window, AdminLoginPage &page, sf::Vector2f mousePos) {
    updateButtonHover(page.loginButton, page.loginButtonText, mousePos);
    updateButtonHover(page.backButton, page.backButtonText, mousePos);

    sf::RectangleShape *fields[1] = { &page.passwordField };
    for (int i = 0; i < 1; i++) {
        fields[i]->setOutlineThickness(2);
        fields[i]->setOutlineColor(i == page.activeField ? sf::Color(50, 110, 180) : sf::Color(150, 150, 150));
    }

    window.draw(page.titleBox);
    window.draw(page.Title);

    window.draw(page.passwordField);
    window.draw(page.passwordFieldText);
    window.draw(page.passwordValueText);

    window.draw(page.loginButton);
    window.draw(page.loginButtonText);
    window.draw(page.backButton);
    window.draw(page.backButtonText);

    window.draw(page.errorText);
}

void setupPassengerMenuePage(PassengerMenuePage &p, sf::Font &font) {
    setupTitleBar(p.titleBox, p.title, font, "Passenger Dashboard");

    p.welcomeMessage.setFont(font);
    p.welcomeMessage.setString("Welcome, Passenger!");
    p.welcomeMessage.setCharacterSize(30);
    p.welcomeMessage.setFillColor(sf::Color::White);
    p.welcomeMessage.setPosition(30, 120);

    float XposButton = (screenWidth - 250.0f) / 2;

    setupButton(p.viewRoutesButton, p.viewRoutesText, font, "View Routes", XposButton, 220);
    setupButton(p.myBookingsButton, p.myBookingsText, font, "My Bookings", XposButton, 310);
    setupButton(p.logoutButton, p.logoutText, font, "Logout", XposButton, 400, 250, &redTex);
}

void drawPassengerMenuePage(sf::RenderWindow &window, PassengerMenuePage &p, sf::Vector2f mousePos) {
    updateButtonHover(p.viewRoutesButton, p.viewRoutesText, mousePos);
    updateButtonHover(p.myBookingsButton, p.myBookingsText, mousePos);
    updateButtonHover(p.logoutButton, p.logoutText, mousePos);

    window.draw(p.titleBox);
    window.draw(p.title);
    window.draw(p.welcomeMessage);

    window.draw(p.viewRoutesButton);
    window.draw(p.viewRoutesText);

    window.draw(p.myBookingsButton);
    window.draw(p.myBookingsText);

    window.draw(p.logoutButton);
    window.draw(p.logoutText);
}

void handlePassengerMenueClick(PassengerMenuePage &p, ViewRoutesPage &r, BookingsPage &b, sf::Font &font, float mx, float my, SCREEN &screen) {
    if (p.viewRoutesButton.getGlobalBounds().contains(mx, my)) {
        fillRoutesTable(r, font);
        screen = VIEWROUTES;
    } else if (p.myBookingsButton.getGlobalBounds().contains(mx, my)) {
        openBookingsPage(b, false, font);
        screen = MYBOOKINGS;
    } else if (p.logoutButton.getGlobalBounds().contains(mx, my)) {
        currentUserId = 0;
        currentUserName = "";
        screen = MAIN;
    }
}

// convert a number to text with one decimal, for example 38.4
string doubleToString(double value) {
    ostringstream oss;
    oss << fixed << setprecision(1) << value;
    return oss.str();
}

// today's date as dd-mm-yyyy
string todayDate() {
    time_t now = time(0);
    tm *t = localtime(&now);
    char buf[20];
    strftime(buf, sizeof(buf), "%d-%m-%Y", t);
    return string(buf);
}

// replace every ';' of a seat list by another text, for example "B3;C3" becomes "B3, C3"
string replaceSemicolon(const string &s, const string &with) {
    string result = "";
    for (size_t i = 0; i < s.size(); i++) {
        if (s[i] == ';') {
            result += with;
        } else {
            result += s[i];
        }
    }
    return result;
}

// seat label from row and column, for example row 2 col 1 gives B3
string seatLabel(int row, int col) {
    string s = "";
    s += (char)('A' + col);
    s += intToString(row + 1);
    return s;
}

// rows 1 and 2 are reserved for women and children
bool isReservedRow(int row) {
    return row < 2;
}

// total fare of a booking (BR3 and BR4)
int calculateFare(int fare, int n, bool student = false) {
    int total = fare * n;
    if (student) {
        total = total - total * 20 / 100;
    }
    return total;
}

// set up one text label
void setupLabel(sf::Text &t, sf::Font &font, string s, int size, sf::Color color, float x, float y) {
    t.setFont(font);
    t.setString(s);
    t.setCharacterSize(size);
    t.setFillColor(color);
    t.setPosition(x, y);
}

// centre button text again after its string changed
void recenterButtonText(sf::Text &text, const sf::RectangleShape &btn) {
    sf::FloatRect tb = text.getLocalBounds();
    text.setOrigin(tb.left + tb.width / 2.0f, tb.top + tb.height / 2.0f);
    text.setPosition(btn.getPosition());
}

// show a message centred at height y (green if ok, red if error)
void setMessage(sf::Text &t, string message, bool ok, float y) {
    t.setString(message);
    t.setFillColor(ok ? sf::Color(80, 220, 120) : sf::Color(255, 90, 90));
    t.setPosition((screenWidth - t.getLocalBounds().width) / 2, y);
}

// find a route by id
bool findRoute(int routeId, Route &result) {
    Route all[MAX_ROUTES];
    int count = 0;
    try {
        loadRoutes(all, count);
    }
    catch (const runtime_error &) {
        return false;
    }
    for (int i = 0; i < count; i++) {
        if (all[i].id == routeId) {
            result = all[i];
            return true;
        }
    }
    return false;
}

// name of a user from his id
string userNameById(int userId) {
    try {
        string name = getCurrentUserName(userId);
        if (name != "") {
            return name;
        }
    }
    catch (const runtime_error &) {
    }
    return "Unknown";
}

// turn one line of bookings file into a Booking
bool parseBooking(const string &line, Booking &b) {
    if (line == "") {
        return false;
    }
    istringstream iss(line);
    string ticket, user, route, labels, n, total, status, date;
    getline(iss, ticket, ',');
    getline(iss, user, ',');
    getline(iss, route, ',');
    getline(iss, labels, ',');
    getline(iss, n, ',');
    getline(iss, total, ',');
    getline(iss, status, ',');
    getline(iss, date);

    b.ticketNo = atoi(ticket.c_str());
    b.userId = atoi(user.c_str());
    b.routeId = atoi(route.c_str());
    b.seatLabels = labels;
    b.seatCount = atoi(n.c_str());
    b.total = atoi(total.c_str());
    b.status = status;
    b.date = date;
    return b.ticketNo > 0;
}

// turn a Booking into one line of bookings file
string bookingToLine(const Booking &b) {
    return intToString(b.ticketNo) + "," + intToString(b.userId) + "," + intToString(b.routeId) + "," +
           b.seatLabels + "," + intToString(b.seatCount) + "," + intToString(b.total) + "," +
           b.status + "," + b.date;
}

// next ticket number
int getNextTicketNo() {
    ifstream file(BOOKINGS_FILE);
    int maxNo = 5000;
    string line;
    while (getline(file, line)) {
        Booking b;
        if (parseBooking(line, b) && b.ticketNo > maxNo) {
            maxNo = b.ticketNo;
        }
    }
    file.close();
    return maxNo + 1;
}

// add one booking at the end of bookings file
void saveBooking(const Booking &b) {
    ofstream file(BOOKINGS_FILE, ios::app);
    if (!file.is_open()) {
        throw runtime_error("Bookings file cannot be opened");
    }
    file << bookingToLine(b) << endl;
    file.close();
}

// find a booking by ticket number
bool findBooking(int ticketNo, Booking &result) {
    ifstream file(BOOKINGS_FILE);
    string line;
    while (getline(file, line)) {
        Booking b;
        if (parseBooking(line, b) && b.ticketNo == ticketNo) {
            result = b;
            file.close();
            return true;
        }
    }
    file.close();
    return false;
}

// count the lines of a file
int countLines(const string &fileName) {
    ifstream file(fileName.c_str());
    string line;
    int n = 0;
    while (getline(file, line)) {
        n++;
    }
    file.close();
    return n;
}

// save the seat map of one route back into seats file
void saveSeatMap(int routeId, char seats[ROWS][COLS]) {
    string pattern = "";
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            pattern += seats[i][j];
        }
    }

    string lines[MAX_ROUTES];
    int ids[MAX_ROUTES];
    int count = 0;
    ifstream in(SEATS_FILE);
    string line;
    while (getline(in, line) && count < MAX_ROUTES) {
        if (line == "") {
            continue;
        }
        istringstream iss(line);
        string idText, rest;
        getline(iss, idText, ',');
        getline(iss, rest);
        ids[count] = atoi(idText.c_str());
        lines[count] = rest;
        count++;
    }
    in.close();

    bool found = false;
    for (int k = 0; k < count; k++) {
        if (ids[k] == routeId) {
            lines[k] = pattern;
            found = true;
        }
    }
    if (!found && count < MAX_ROUTES) {
        ids[count] = routeId;
        lines[count] = pattern;
        count++;
    }

    ofstream out(SEATS_FILE);
    if (!out.is_open()) {
        throw runtime_error("Seats file cannot be opened");
    }
    for (int k = 0; k < count; k++) {
        out << ids[k] << "," << lines[k] << endl;
    }
    out.close();
}

// cancel a booking: seats become free, status becomes Cancelled, returns the refund (80%)
double cancelBooking(int ticketNo, int userId) {
    int n = countLines(BOOKINGS_FILE);
    if (n == 0) {
        throw runtime_error("No bookings found");
    }
    string *lines = new string[n];
    ifstream in(BOOKINGS_FILE);
    string line;
    int count = 0;
    while (count < n && getline(in, line)) {
        lines[count] = line;
        count++;
    }
    in.close();

    int found = -1;
    Booking b;
    for (int k = 0; k < count; k++) {
        Booking t;
        if (parseBooking(lines[k], t) && t.ticketNo == ticketNo) {
            found = k;
            b = t;
        }
    }
    if (found < 0 || b.userId != userId) {
        delete[] lines;
        throw runtime_error("Ticket not found");
    }
    if (b.status != "Active") {
        delete[] lines;
        throw runtime_error("Ticket is already cancelled");
    }

    char seats[ROWS][COLS];
    loadSeatMap(b.routeId, seats);
    istringstream iss(b.seatLabels);
    string label;
    while (getline(iss, label, ';')) {
        int col = label[0] - 'A';
        int row = atoi(label.substr(1).c_str()) - 1;
        if (row >= 0 && row < ROWS && col >= 0 && col < COLS) {
            seats[row][col] = 'O';
        }
    }
    b.status = "Cancelled";
    lines[found] = bookingToLine(b);

    try {
        saveSeatMap(b.routeId, seats);
        ofstream out(BOOKINGS_FILE);
        if (!out.is_open()) {
            throw runtime_error("Bookings file cannot be opened");
        }
        for (int k = 0; k < count; k++) {
            if (lines[k] != "") {
                out << lines[k] << endl;
            }
        }
        out.close();
    }
    catch (const runtime_error &) {
        delete[] lines;
        throw;
    }
    delete[] lines;
    return b.total * 80 / 100.0;
}

// turn a Route into one line of routes file
string routeToLine(const Route &r) {
    return intToString(r.id) + "," + r.name + "," + r.time + "," + r.busNo + "," +
           intToString(r.seats) + "," + intToString(r.fare);
}

// next route id (error when all route places are used)
int getNextRouteId() {
    Route all[MAX_ROUTES];
    int count = 0;
    try {
        loadRoutes(all, count);
    }
    catch (const runtime_error &) {
        count = 0;
    }
    if (count >= MAX_ROUTES) {
        throw runtime_error("Route limit reached (" + intToString(MAX_ROUTES) + ")");
    }
    int maxId = 0;
    for (int i = 0; i < count; i++) {
        if (all[i].id > maxId) {
            maxId = all[i].id;
        }
    }
    return maxId + 1;
}

// add a new route at the end of routes file
void appendRoute(const Route &r) {
    ofstream file(ROUTES_FILE, ios::app);
    if (!file.is_open()) {
        throw runtime_error("Routes file cannot be opened");
    }
    file << routeToLine(r) << endl;
    file.close();
}

// change one route inside routes file
void replaceRoute(const Route &r) {
    int n = countLines(ROUTES_FILE);
    if (n == 0) {
        throw runtime_error("Routes file cannot be opened");
    }
    string *lines = new string[n];
    ifstream in(ROUTES_FILE);
    string line;
    int count = 0;
    while (count < n && getline(in, line)) {
        istringstream iss(line);
        string idText;
        getline(iss, idText, ',');
        if (atoi(idText.c_str()) == r.id) {
            lines[count] = routeToLine(r);
        } else {
            lines[count] = line;
        }
        count++;
    }
    in.close();

    ofstream out(ROUTES_FILE);
    if (!out.is_open()) {
        delete[] lines;
        throw runtime_error("Routes file cannot be opened");
    }
    for (int k = 0; k < count; k++) {
        if (lines[k] != "") {
            out << lines[k] << endl;
        }
    }
    out.close();
    delete[] lines;
}


// x position of each column of the bookings table
const float BOOK_COL_X[6] = {30, 85, 195, 385, 495, 560};

// setup bookings page (called once)
void setupBookingsPage(BookingsPage &p, sf::Font &font) {
    setupTitleBar(p.titleBox, p.title, font, "My Bookings");

    p.headerBox.setSize(sf::Vector2f(610, 30));
    p.headerBox.setFillColor(sf::Color(19, 137, 124));
    p.headerBox.setPosition(20, 90);

    string names[6] = {"Ticket", "Date", "Route", "Seats", "Fare", "Status"};
    for (int i = 0; i < 6; i++) {
        setupLabel(p.headers[i], font, names[i], 16, sf::Color::White, BOOK_COL_X[i], 95);
    }

    setupLabel(p.messageText, font, "", 16, sf::Color::White, 0, 470);
    setupButton(p.backButton, p.backText, font, "Back", 350, 520, 100, &redTex);
    p.count = 0;
    p.adminMode = false;
}

// load the bookings and fill the rows (passenger: own bookings, admin: all bookings)
void openBookingsPage(BookingsPage &p, bool adminMode, sf::Font &font) {
    p.adminMode = adminMode;
    p.count = 0;
    p.title.setString(adminMode ? "All Bookings" : "My Bookings");
    setTextCenterButton(p.title, p.titleBox);
    p.headers[1].setString(adminMode ? "Passenger" : "Date");

    ifstream file(BOOKINGS_FILE);
    string line;
    while (getline(file, line)) {
        Booking b;
        if (!parseBooking(line, b)) {
            continue;
        }
        if (!adminMode && b.userId != currentUserId) {
            continue;
        }
        if (p.count == MAX_SHOW) {
            for (int k = 1; k < MAX_SHOW; k++) {
                p.list[k - 1] = p.list[k];
            }
            p.count--;
        }
        p.list[p.count] = b;
        p.count++;
    }
    file.close();

    if (p.count == 0) {
        setMessage(p.messageText, "No bookings yet", false, 200);
    } else {
        setMessage(p.messageText, "", true, 470);
    }

    for (int i = 0; i < p.count; i++) {
        float y = 125 + i * 38;
        Booking &b = p.list[i];

        p.rowBox[i].setSize(sf::Vector2f(610, 36));
        p.rowBox[i].setPosition(20, y);
        p.rowBox[i].setFillColor(i % 2 == 0 ? sf::Color(255, 255, 255, 235) : sf::Color(222, 234, 246, 235));

        Route r;
        string routeName = "Route " + intToString(b.routeId);
        if (findRoute(b.routeId, r)) {
            routeName = r.name;
        }
        string second = adminMode ? userNameById(b.userId).substr(0, 12) : b.date;
        string values[6] = {
            intToString(b.ticketNo),
            second,
            routeName,
            replaceSemicolon(b.seatLabels, ","),
            "Rs " + intToString(b.total),
            b.status
        };
        for (int j = 0; j < 6; j++) {
            setupLabel(p.cells[i][j], font, values[j], 13, sf::Color::Black, BOOK_COL_X[j], y + 9);
        }

        p.viewButton[i].setSize(sf::Vector2f(60, 30));
        p.viewButton[i].setPosition(640, y + 3);
        p.viewButton[i].setFillColor(sf::Color(19, 137, 124));
        setupLabel(p.viewText[i], font, "View", 15, sf::Color::White, 0, 0);
        setTextCenterButton(p.viewText[i], p.viewButton[i]);

        p.cancelButton[i].setSize(sf::Vector2f(70, 30));
        p.cancelButton[i].setPosition(705, y + 3);
        p.cancelButton[i].setFillColor(sf::Color(200, 60, 60));
        setupLabel(p.cancelText[i], font, "Cancel", 15, sf::Color::White, 0, 0);
        setTextCenterButton(p.cancelText[i], p.cancelButton[i]);
    }
}

// draw bookings page
void drawBookingsPage(sf::RenderWindow &window, BookingsPage &p, sf::Vector2f mousePos) {
    updateButtonHover(p.backButton, p.backText, mousePos);

    window.draw(p.titleBox);
    window.draw(p.title);
    window.draw(p.headerBox);
    for (int i = 0; i < 6; i++) {
        window.draw(p.headers[i]);
    }
    for (int i = 0; i < p.count; i++) {
        window.draw(p.rowBox[i]);
        for (int j = 0; j < 6; j++) {
            window.draw(p.cells[i][j]);
        }
        if (!p.adminMode) {
            bool viewHover = p.viewButton[i].getGlobalBounds().contains(mousePos);
            p.viewButton[i].setFillColor(viewHover ? sf::Color(40, 170, 155) : sf::Color(19, 137, 124));

            if (p.list[i].status == "Active") {
                bool cancelHover = p.cancelButton[i].getGlobalBounds().contains(mousePos);
                p.cancelButton[i].setFillColor(cancelHover ? sf::Color(230, 90, 90) : sf::Color(200, 60, 60));
            } else {
                p.cancelButton[i].setFillColor(sf::Color(110, 110, 110));
            }
            window.draw(p.viewButton[i]);
            window.draw(p.viewText[i]);
            window.draw(p.cancelButton[i]);
            window.draw(p.cancelText[i]);
        }
    }
    window.draw(p.messageText);
    window.draw(p.backButton);
    window.draw(p.backText);
}

// setup ticket page (called once)
void setupTicketPage(TicketPage &p, sf::Font &font) {
    setupTitleBar(p.titleBox, p.title, font, "Your Ticket");

    p.card.setSize(sf::Vector2f(500, 400));
    p.card.setPosition(150, 70);
    p.card.setFillColor(sf::Color(255, 255, 255, 240));

    for (int k = 0; k < 9; k++) {
        setupLabel(p.line[k], font, "", 20, sf::Color::Black, 180, 95 + k * 40);
    }

    setupButton(p.saveButton, p.saveText, font, "Save ticket as text file", 150, 485);
    setupButton(p.backButton, p.backText, font, "My bookings", 420, 485, 250, &redTex);
    setupLabel(p.messageText, font, "", 16, sf::Color(80, 220, 120), 150, 550);
    p.ticketNo = 0;
}

// fill the ticket page with the data of one booking
void openTicketPage(TicketPage &p, int ticketNo) {
    p.ticketNo = ticketNo;
    p.messageText.setString("");
    for (int k = 0; k < 9; k++) {
        p.textLine[k] = "";
    }

    Booking b;
    if (!findBooking(ticketNo, b)) {
        p.textLine[0] = "Ticket not found";
    } else {
        Route r;
        string routeName = "Unknown", busNo = "-", departs = "-";
        if (findRoute(b.routeId, r)) {
            routeName = r.name;
            busNo = r.busNo;
            departs = r.time;
        }
        p.textLine[0] = "Ticket No: " + intToString(b.ticketNo);
        p.textLine[1] = "Passenger: " + userNameById(b.userId);
        p.textLine[2] = "Route: " + routeName;
        p.textLine[3] = "Bus: " + busNo + "     Departs: " + departs;
        p.textLine[4] = "Date: " + (b.date == "" ? string("-") : b.date);
        p.textLine[5] = "Seats: " + replaceSemicolon(b.seatLabels, ", ");
        p.textLine[6] = "Number of seats: " + intToString(b.seatCount);
        p.textLine[7] = "Total fare: Rs " + intToString(b.total);
        p.textLine[8] = "Status: " + b.status;
    }
    for (int k = 0; k < 9; k++) {
        p.line[k].setString(p.textLine[k]);
    }
}

// draw ticket page
void drawTicketPage(sf::RenderWindow &window, TicketPage &p, sf::Vector2f mousePos) {
    updateButtonHover(p.saveButton, p.saveText, mousePos);
    updateButtonHover(p.backButton, p.backText, mousePos);

    window.draw(p.titleBox);
    window.draw(p.title);
    window.draw(p.card);
    for (int k = 0; k < 9; k++) {
        window.draw(p.line[k]);
    }
    window.draw(p.saveButton);
    window.draw(p.saveText);
    window.draw(p.backButton);
    window.draw(p.backText);
    window.draw(p.messageText);
}

// handle clicks on the ticket page
void handleTicketClick(TicketPage &p, BookingsPage &b, sf::Font &font, float mx, float my, SCREEN &screen) {
    if (p.backButton.getGlobalBounds().contains(mx, my)) {
        openBookingsPage(b, false, font);
        screen = MYBOOKINGS;
    } else if (p.saveButton.getGlobalBounds().contains(mx, my)) {
        string fileName = "ticket_" + intToString(p.ticketNo) + ".txt";
        ofstream file(fileName.c_str());
        if (!file.is_open()) {
            p.messageText.setFillColor(sf::Color(255, 90, 90));
            p.messageText.setString("Ticket file cannot be saved");
            return;
        }
        for (int k = 0; k < 9; k++) {
            file << p.textLine[k] << endl;
        }
        file.close();
        p.messageText.setFillColor(sf::Color(80, 220, 120));
        p.messageText.setString("Saved as " + fileName);
    }
}

// handle clicks on the bookings page
void handleBookingsClick(BookingsPage &p, TicketPage &tp, sf::Font &font, float mx, float my, SCREEN &screen) {
    if (p.backButton.getGlobalBounds().contains(mx, my)) {
        screen = p.adminMode ? ADMINMENU : PASSANGERMENUE;
        return;
    }
    if (p.adminMode) {
        return;
    }
    for (int i = 0; i < p.count; i++) {
        if (p.viewButton[i].getGlobalBounds().contains(mx, my)) {
            openTicketPage(tp, p.list[i].ticketNo);
            screen = TICKET;
            return;
        }
        if (p.cancelButton[i].getGlobalBounds().contains(mx, my) && p.list[i].status == "Active") {
            int ticketNo = p.list[i].ticketNo;
            try {
                double refund = cancelBooking(ticketNo, currentUserId);
                openBookingsPage(p, false, font);
                setMessage(p.messageText, "Ticket " + intToString(ticketNo) + " cancelled. Refund: Rs " + doubleToString(refund), true, 470);
            }
            catch (const runtime_error &error) {
                setMessage(p.messageText, error.what(), false, 470);
            }
            return;
        }
    }
}

// x position of each seat column and y of the first seat row
const float SEAT_X[COLS] = {60, 125, 215, 280};
const float SEAT_Y0 = 130;

// setup seat map page (called once)
void setupSeatMapPage(SeatMapPage &p, sf::Font &font) {
    setupTitleBar(p.titleBox, p.title, font, "Choose your seats");

    setupLabel(p.routeInfo, font, "", 18, sf::Color(200, 215, 235), 30, 62);
    setupLabel(p.reservedNote, font, "Rows 1-2 reserved\nwomen & children", 12, sf::Color(255, 120, 190), 345, 128);

    for (int j = 0; j < COLS; j++) {
        setupLabel(p.colLabel[j], font, string(1, (char)('A' + j)), 16, sf::Color(150, 180, 230), SEAT_X[j] + 22, 98);
    }

    for (int i = 0; i < ROWS; i++) {
        float y = SEAT_Y0 + i * 38;
        setupLabel(p.rowLabel[i], font, intToString(i + 1), 16, sf::Color(150, 180, 230), (i < 9) ? 36 : 30, y + 6);
        for (int j = 0; j < COLS; j++) {
            p.seatBox[i][j].setSize(sf::Vector2f(55, 32));
            p.seatBox[i][j].setPosition(SEAT_X[j], y);
            if (isReservedRow(i)) {
                p.seatBox[i][j].setOutlineThickness(2);
                p.seatBox[i][j].setOutlineColor(sf::Color(255, 120, 190));
            }
            setupLabel(p.seatText[i][j], font, seatLabel(i, j), 14, sf::Color::White, 0, 0);
            setTextCenterButton(p.seatText[i][j], p.seatBox[i][j]);
        }
    }

    sf::Color legendColor[3] = {sf::Color(60, 170, 80), sf::Color(200, 70, 70), sf::Color(245, 200, 40)};
    string legendName[3] = {"Free", "Booked", "Selected"};
    float legendX[3] = {60, 160, 270};
    for (int k = 0; k < 3; k++) {
        p.legendBox[k].setSize(sf::Vector2f(18, 18));
        p.legendBox[k].setPosition(legendX[k], 525);
        p.legendBox[k].setFillColor(legendColor[k]);
        setupLabel(p.legendText[k], font, legendName[k], 15, sf::Color::White, legendX[k] + 26, 524);
    }

    setupButton(p.studentButton, p.studentText, font, "Student discount (20%): NO", 480, 95);
    setupButton(p.typeButton, p.typeText, font, "Type: General", 470, 155);
    setupButton(p.confirmButton, p.confirmText, font, "Confirm booking", 470, 440);
    setupButton(p.backButton, p.backText, font, "Back to routes", 470, 500, 250, &redTex);

    setupLabel(p.fareInfo, font, "", 18, sf::Color::White, 470, 225);
    setupLabel(p.freeInfo, font, "", 18, sf::Color::White, 470, 250);
    setupLabel(p.selectedInfo, font, "", 18, sf::Color::White, 470, 275);
    setupLabel(p.hintText, font, "Choose 1 to 4 seats", 14, sf::Color(150, 160, 180), 470, 303);
    setupLabel(p.totalText, font, "", 26, sf::Color(245, 200, 40), 470, 335);
    setupLabel(p.messageText, font, "", 15, sf::Color(255, 90, 90), 470, 392);

    p.selectedCount = 0;
    p.isStudent = false;
    p.passengerType = 0;
}

// refresh seat colours, selected list, fare and button texts
void refreshSeatPage(SeatMapPage &p) {
    string typeNames[3] = {"General", "Woman", "Child"};
    p.selectedCount = 0;
    int freeCount = 0;
    string chosen = "";

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (p.selected[i][j]) {
                p.selectedCount++;
                if (chosen != "") {
                    chosen += ", ";
                }
                chosen += seatLabel(i, j);
            }
            if (p.seats[i][j] == 'O') {
                freeCount++;
            }

            if (p.seats[i][j] == 'X') {
                p.seatBox[i][j].setFillColor(sf::Color(200, 70, 70));
            } else if (p.selected[i][j]) {
                p.seatBox[i][j].setFillColor(sf::Color(245, 200, 40));
            } else {
                p.seatBox[i][j].setFillColor(sf::Color(60, 170, 80));
            }
            p.seatText[i][j].setFillColor(p.selected[i][j] ? sf::Color::Black : sf::Color::White);
        }
    }

    p.freeInfo.setString("Free seats: " + intToString(freeCount));
    p.selectedInfo.setString("Selected: " + (chosen == "" ? string("none") : chosen));
    int total = calculateFare(p.route.fare, p.selectedCount, p.isStudent);
    p.totalText.setString("Total fare: Rs " + intToString(total));

    p.studentText.setString(string("Student discount (20%): ") + (p.isStudent ? "YES" : "NO"));
    p.typeText.setString("Type: " + typeNames[p.passengerType]);
    recenterButtonText(p.studentText, p.studentButton);
    recenterButtonText(p.typeText, p.typeButton);
}

// show a message under the total fare (green if ok, red if error)
void setSeatMessage(SeatMapPage &p, string message, bool ok) {
    p.messageText.setString(message);
    p.messageText.setFillColor(ok ? sf::Color(80, 220, 120) : sf::Color(255, 90, 90));
}

// open the seat page for a route
void openSeatPage(SeatMapPage &p, const Route &r) {
    p.route = r;
    loadSeatMap(r.id, p.seats);
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            p.selected[i][j] = false;
        }
    }
    p.isStudent = false;
    p.passengerType = 0;
    p.routeInfo.setString("R" + intToString(r.id) + ": " + r.name + "   (" + r.time + ", " + r.busNo + ")");
    p.fareInfo.setString("Fare per seat: Rs " + intToString(r.fare));
    setSeatMessage(p, "", true);
    refreshSeatPage(p);
    if (countBookedSeats(r.id) >= ROWS * COLS) {
        setSeatMessage(p, "Bus is full - booking closed", false);
    }
}

// draw seat map page
void drawSeatMapPage(sf::RenderWindow &window, SeatMapPage &p, sf::Vector2f mousePos) {
    updateButtonHover(p.studentButton, p.studentText, mousePos);
    updateButtonHover(p.typeButton, p.typeText, mousePos);
    updateButtonHover(p.confirmButton, p.confirmText, mousePos);
    updateButtonHover(p.backButton, p.backText, mousePos);

    window.draw(p.titleBox);
    window.draw(p.title);
    window.draw(p.routeInfo);
    window.draw(p.reservedNote);

    for (int j = 0; j < COLS; j++) {
        window.draw(p.colLabel[j]);
    }
    for (int i = 0; i < ROWS; i++) {
        window.draw(p.rowLabel[i]);
        for (int j = 0; j < COLS; j++) {
            window.draw(p.seatBox[i][j]);
            window.draw(p.seatText[i][j]);
        }
    }
    for (int k = 0; k < 3; k++) {
        window.draw(p.legendBox[k]);
        window.draw(p.legendText[k]);
    }

    window.draw(p.studentButton);
    window.draw(p.studentText);
    window.draw(p.typeButton);
    window.draw(p.typeText);
    window.draw(p.fareInfo);
    window.draw(p.freeInfo);
    window.draw(p.selectedInfo);
    window.draw(p.hintText);
    window.draw(p.totalText);
    window.draw(p.messageText);
    window.draw(p.confirmButton);
    window.draw(p.confirmText);
    window.draw(p.backButton);
    window.draw(p.backText);
}

// check the rules and save the booking, returns the ticket number (0 if not booked)
int confirmBooking(SeatMapPage &p) {
    if (p.selectedCount < 1 || p.selectedCount > 4) {
        setSeatMessage(p, "Select 1 to 4 seats", false);
        return 0;
    }

    char fresh[ROWS][COLS];
    loadSeatMap(p.route.id, fresh);

    string labels = "";
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (!p.selected[i][j]) {
                continue;
            }
            if (fresh[i][j] == 'X') {
                setSeatMessage(p, "Seat " + seatLabel(i, j) + " was just booked", false);
                p.selected[i][j] = false;
                p.seats[i][j] = 'X';
                refreshSeatPage(p);
                return 0;
            }
            if (isReservedRow(i) && p.passengerType == 0) {
                setSeatMessage(p, "Rows 1-2: women & children only", false);
                return 0;
            }
            if (labels != "") {
                labels += ";";
            }
            labels += seatLabel(i, j);
            fresh[i][j] = 'X';
        }
    }

    Booking b;
    b.ticketNo = getNextTicketNo();
    b.userId = currentUserId;
    b.routeId = p.route.id;
    b.seatLabels = labels;
    b.seatCount = p.selectedCount;
    b.total = calculateFare(p.route.fare, p.selectedCount, p.isStudent);
    b.status = "Active";
    b.date = todayDate();

    try {
        saveSeatMap(p.route.id, fresh);
        saveBooking(b);
    }
    catch (const runtime_error &error) {
        setSeatMessage(p, error.what(), false);
        return 0;
    }

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            p.seats[i][j] = fresh[i][j];
            p.selected[i][j] = false;
        }
    }
    refreshSeatPage(p);
    return b.ticketNo;
}

// handle clicks on the seat map page
void handleSeatMapClick(SeatMapPage &p, ViewRoutesPage &r, TicketPage &tp, sf::Font &font, float mx, float my, SCREEN &screen) {
    if (p.backButton.getGlobalBounds().contains(mx, my)) {
        fillRoutesTable(r, font);
        screen = VIEWROUTES;
        return;
    }
    if (p.studentButton.getGlobalBounds().contains(mx, my)) {
        p.isStudent = !p.isStudent;
        setSeatMessage(p, "", true);
        refreshSeatPage(p);
        return;
    }
    if (p.typeButton.getGlobalBounds().contains(mx, my)) {
        p.passengerType = (p.passengerType + 1) % 3;
        setSeatMessage(p, "", true);
        refreshSeatPage(p);
        return;
    }
    if (p.confirmButton.getGlobalBounds().contains(mx, my)) {
        int ticketNo = confirmBooking(p);
        if (ticketNo > 0) {
            openTicketPage(tp, ticketNo);
            screen = TICKET;
        }
        return;
    }

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (!p.seatBox[i][j].getGlobalBounds().contains(mx, my)) {
                continue;
            }
            if (p.seats[i][j] == 'X') {
                setSeatMessage(p, "Seat " + seatLabel(i, j) + " is already booked", false);
            } else if (p.selected[i][j]) {
                p.selected[i][j] = false;
                setSeatMessage(p, "", true);
            } else if (p.selectedCount >= 4) {
                setSeatMessage(p, "Only 1 to 4 seats allowed", false);
            } else if (isReservedRow(i) && p.passengerType == 0) {
                setSeatMessage(p, "Rows 1-2: women & children only", false);
            } else {
                p.selected[i][j] = true;
                setSeatMessage(p, "", true);
            }
            refreshSeatPage(p);
            return;
        }
    }
}

// setup admin menu page
void setupAdminMenuPage(AdminMenuPage &p, sf::Font &font) {
    setupTitleBar(p.titleBox, p.title, font, "Administrator Dashboard");
    float x = (screenWidth - 250.0f) / 2;
    setupButton(p.routesButton, p.routesText, font, "Manage Routes", x, 150);
    setupButton(p.bookingsButton, p.bookingsText, font, "All Bookings", x, 230);
    setupButton(p.reportButton, p.reportText, font, "Revenue Report", x, 310);
    setupButton(p.logoutButton, p.logoutText, font, "Logout", x, 400, 250, &redTex);
}

// draw admin menu page
void drawAdminMenuPage(sf::RenderWindow &window, AdminMenuPage &p, sf::Vector2f mousePos) {
    updateButtonHover(p.routesButton, p.routesText, mousePos);
    updateButtonHover(p.bookingsButton, p.bookingsText, mousePos);
    updateButtonHover(p.reportButton, p.reportText, mousePos);
    updateButtonHover(p.logoutButton, p.logoutText, mousePos);

    window.draw(p.titleBox);
    window.draw(p.title);
    window.draw(p.routesButton);
    window.draw(p.routesText);
    window.draw(p.bookingsButton);
    window.draw(p.bookingsText);
    window.draw(p.reportButton);
    window.draw(p.reportText);
    window.draw(p.logoutButton);
    window.draw(p.logoutText);
}

// setup the admin routes page (called once)
void setupAdminRoutesPage(AdminRoutesPage &p, sf::Font &font) {
    setupViewRoutesPage(p.table, font);
    p.table.title.setString("Manage Routes");
    setTextCenterButton(p.table.title, p.table.titleBox);
    setupButton(p.addButton, p.addText, font, "Add route", 470, 520);
}

// load the routes into the admin table and change the Book buttons into Edit buttons
void openAdminRoutes(AdminRoutesPage &p, sf::Font &font) {
    fillRoutesTable(p.table, font);
    for (int i = 0; i < p.table.routeCount; i++) {
        p.table.bookText[i].setString("Edit");
        setTextCenterButton(p.table.bookText[i], p.table.bookButton[i]);
    }
}

// draw the admin routes page
void drawAdminRoutesPage(sf::RenderWindow &window, AdminRoutesPage &p, sf::Vector2f mousePos) {
    updateButtonHover(p.addButton, p.addText, mousePos);
    drawViewRoutesPage(window, p.table, mousePos);
    window.draw(p.addButton);
    window.draw(p.addText);
}

// setup the route form page (called once)
void setupRouteFormPage(RouteFormPage &p, sf::Font &font) {
    setupTitleBar(p.titleBox, p.title, font, "Add route");
    setupLabel(p.errorText, font, "", 18, sf::Color(255, 90, 90), 0, 100);

    string names[4] = {"Route name:", "Departure time (HH:MM):", "Bus number:", "Fare (Rs):"};
    for (int k = 0; k < 4; k++) {
        float y = 150 + k * 75;
        p.fieldBox[k].setSize(sf::Vector2f(400, 40));
        p.fieldBox[k].setFillColor(sf::Color::White);
        p.fieldBox[k].setPosition(200, y);
        setupLabel(p.label[k], font, names[k], 15, sf::Color::White, 200, y - 24);
        setupValueText(p.valueText[k], font, p.fieldBox[k]);
        p.value[k] = "";
    }

    setupButton(p.saveButton, p.saveText, font, "Save", 300, 450, 100);
    setupButton(p.backButton, p.backText, font, "Back", 430, 450, 100, &redTex);
    p.activeField = -1;
    p.isNew = true;
}

// open the route form (new route or edit an old one)
void openRouteForm(RouteFormPage &p, bool isNew, const Route &r) {
    p.isNew = isNew;
    p.route = r;
    p.activeField = -1;
    p.title.setString(isNew ? string("Add route") : "Edit route R" + intToString(r.id));
    setTextCenterButton(p.title, p.titleBox);

    p.value[0] = isNew ? "" : r.name;
    p.value[1] = isNew ? "" : r.time;
    p.value[2] = isNew ? "" : r.busNo;
    p.value[3] = isNew ? "" : intToString(r.fare);
    for (int k = 0; k < 4; k++) {
        p.valueText[k].setString(p.value[k]);
    }
    setMessage(p.errorText, "", false, 100);
}

// check a time written as HH:MM
bool isValidTime(const string &t) {
    if (t.size() != 5 || t[2] != ':') {
        return false;
    }
    for (int i = 0; i < 5; i++) {
        if (i != 2 && (t[i] < '0' || t[i] > '9')) {
            return false;
        }
    }
    int hour = atoi(t.substr(0, 2).c_str());
    int minute = atoi(t.substr(3, 2).c_str());
    return hour <= 23 && minute <= 59;
}

// check the route form, returns an error message or ""
string checkRouteForm(const RouteFormPage &p) {
    if (p.value[0] == "") {
        return "Route name is required";
    }
    if (!isValidTime(p.value[1])) {
        return "Time must look like 08:30";
    }
    if (p.value[2] == "") {
        return "Bus number is required";
    }
    if (p.value[3] == "" || atoi(p.value[3].c_str()) <= 0) {
        return "Fare must be a number above 0";
    }
    return "";
}

// handle typed text on the route form
void handleRouteFormText(RouteFormPage &p, unsigned int ch) {
    if (p.activeField < 0) {
        return;
    }
    string &s = p.value[p.activeField];

    if (ch == 8) {
        if (!s.empty()) {
            s.pop_back();
        }
    } else if (ch >= 32 && ch < 127 && ch != ',' && s.size() < 30) {
        bool isDigit = (ch >= '0' && ch <= '9');
        if (p.activeField == 1 && !isDigit && ch != ':') {
            return;
        }
        if (p.activeField == 1 && s.size() >= 5) {
            return;
        }
        if (p.activeField == 3 && (!isDigit || s.size() >= 5)) {
            return;
        }
        s += (char)ch;
    }
    for (int k = 0; k < 4; k++) {
        p.valueText[k].setString(p.value[k]);
    }
}

// handle clicks on the route form
void handleRouteFormClick(RouteFormPage &p, AdminRoutesPage &ar, sf::Font &font, float mx, float my, SCREEN &screen) {
    for (int k = 0; k < 4; k++) {
        if (p.fieldBox[k].getGlobalBounds().contains(mx, my)) {
            p.activeField = k;
            return;
        }
    }
    if (p.backButton.getGlobalBounds().contains(mx, my)) {
        screen = ADMINROUTES;
    } else if (p.saveButton.getGlobalBounds().contains(mx, my)) {
        string error = checkRouteForm(p);
        if (error != "") {
            setMessage(p.errorText, error, false, 100);
            return;
        }
        try {
            Route r = p.route;
            r.name = p.value[0];
            r.time = p.value[1];
            r.busNo = p.value[2];
            r.fare = atoi(p.value[3].c_str());
            if (p.isNew) {
                r.id = getNextRouteId();
                r.seats = ROWS * COLS;
                appendRoute(r);
            } else {
                replaceRoute(r);
            }
            openAdminRoutes(ar, font);
            screen = ADMINROUTES;
        }
        catch (const runtime_error &e) {
            setMessage(p.errorText, e.what(), false, 100);
        }
    } else {
        p.activeField = -1;
    }
}

// draw the route form page
void drawRouteFormPage(sf::RenderWindow &window, RouteFormPage &p, sf::Vector2f mousePos) {
    updateButtonHover(p.saveButton, p.saveText, mousePos);
    updateButtonHover(p.backButton, p.backText, mousePos);

    window.draw(p.titleBox);
    window.draw(p.title);
    for (int k = 0; k < 4; k++) {
        p.fieldBox[k].setOutlineThickness(2);
        p.fieldBox[k].setOutlineColor(k == p.activeField ? sf::Color(50, 110, 180) : sf::Color(150, 150, 150));
        window.draw(p.label[k]);
        window.draw(p.fieldBox[k]);
        window.draw(p.valueText[k]);
    }
    window.draw(p.saveButton);
    window.draw(p.saveText);
    window.draw(p.backButton);
    window.draw(p.backText);
    window.draw(p.errorText);
}

// handle clicks on the admin routes page
void handleAdminRoutesClick(AdminRoutesPage &p, RouteFormPage &form, float mx, float my, SCREEN &screen) {
    if (p.table.backButton.getGlobalBounds().contains(mx, my)) {
        screen = ADMINMENU;
        return;
    }
    if (p.addButton.getGlobalBounds().contains(mx, my)) {
        Route blank;
        blank.id = 0;
        blank.seats = ROWS * COLS;
        blank.fare = 0;
        openRouteForm(form, true, blank);
        screen = ROUTEFORM;
        return;
    }
    for (int i = 0; i < p.table.routeCount; i++) {
        if (p.table.bookButton[i].getGlobalBounds().contains(mx, my)) {
            openRouteForm(form, false, p.table.routes[i]);
            screen = ROUTEFORM;
            return;
        }
    }
}


// x position of each column of the report table
const float REPORT_COL_X[5] = {30, 330, 410, 510, 620};

// setup report page (called once)
void setupReportPage(ReportPage &p, sf::Font &font) {
    setupTitleBar(p.titleBox, p.title, font, "Revenue Report");

    p.headerBox.setSize(sf::Vector2f(760, 30));
    p.headerBox.setFillColor(sf::Color(19, 137, 124));
    p.headerBox.setPosition(20, 90);

    string names[5] = {"Route", "Active", "Cancelled", "Seats sold", "Revenue"};
    for (int i = 0; i < 5; i++) {
        setupLabel(p.headers[i], font, names[i], 16, sf::Color::White, REPORT_COL_X[i], 95);
    }
    setupLabel(p.messageText, font, "", 18, sf::Color(255, 90, 90), 0, 200);
    setupButton(p.backButton, p.backText, font, "Back", 350, 520, 100, &redTex);
    p.rowCount = 0;
}

// put one row of text into the report table
void setReportRow(ReportPage &p, int i, const string values[5], sf::Font &font, bool isTotal) {
    float y = 125 + i * 34;
    p.rowBox[i].setSize(sf::Vector2f(760, 32));
    p.rowBox[i].setPosition(20, y);
    if (isTotal) {
        p.rowBox[i].setFillColor(sf::Color(255, 235, 160, 240));
    } else {
        p.rowBox[i].setFillColor(i % 2 == 0 ? sf::Color(255, 255, 255, 235) : sf::Color(222, 234, 246, 235));
    }
    for (int j = 0; j < 5; j++) {
        setupLabel(p.cells[i][j], font, values[j], 15, sf::Color::Black, REPORT_COL_X[j], y + 6);
    }
}

// calculate the report: bookings per route and the total revenue
void openReportPage(ReportPage &p, sf::Font &font) {
    p.rowCount = 0;
    setMessage(p.messageText, "", false, 200);

    Route all[MAX_ROUTES];
    int n = 0;
    try {
        loadRoutes(all, n);
    }
    catch (const runtime_error &error) {
        setMessage(p.messageText, error.what(), false, 200);
        return;
    }

    int totalActive = 0, totalCancelled = 0, totalSeats = 0;
    double totalRevenue = 0;

    for (int i = 0; i < n; i++) {
        int active = 0, cancelled = 0, seatsSold = 0;
        double revenue = 0;

        ifstream file(BOOKINGS_FILE);
        string line;
        while (getline(file, line)) {
            Booking b;
            if (!parseBooking(line, b) || b.routeId != all[i].id) {
                continue;
            }
            if (b.status == "Active") {
                active++;
                seatsSold += b.seatCount;
                revenue += b.total;
            } else {
                cancelled++;
                revenue += b.total * 20 / 100.0;
            }
        }
        file.close();

        string values[5] = {all[i].name, intToString(active), intToString(cancelled),
                            intToString(seatsSold), "Rs " + doubleToString(revenue)};
        setReportRow(p, i, values, font, false);

        totalActive += active;
        totalCancelled += cancelled;
        totalSeats += seatsSold;
        totalRevenue += revenue;
    }

    string totals[5] = {"TOTAL", intToString(totalActive), intToString(totalCancelled),
                        intToString(totalSeats), "Rs " + doubleToString(totalRevenue)};
    setReportRow(p, n, totals, font, true);
    p.rowCount = n + 1;
}

// draw report page
void drawReportPage(sf::RenderWindow &window, ReportPage &p, sf::Vector2f mousePos) {
    updateButtonHover(p.backButton, p.backText, mousePos);

    window.draw(p.titleBox);
    window.draw(p.title);
    window.draw(p.headerBox);
    for (int i = 0; i < 5; i++) {
        window.draw(p.headers[i]);
    }
    for (int i = 0; i < p.rowCount; i++) {
        window.draw(p.rowBox[i]);
        for (int j = 0; j < 5; j++) {
            window.draw(p.cells[i][j]);
        }
    }
    window.draw(p.messageText);
    window.draw(p.backButton);
    window.draw(p.backText);
}

// handle clicks on the report and admin menu pages
void handleReportClick(ReportPage &p, float mx, float my, SCREEN &screen) {
    if (p.backButton.getGlobalBounds().contains(mx, my)) {
        screen = ADMINMENU;
    }
}

// handle clicks on the admin menu
void handleAdminMenuClick(AdminMenuPage &p, AdminRoutesPage &ar, BookingsPage &b, ReportPage &rp, sf::Font &font, float mx, float my, SCREEN &screen) {
    if (p.routesButton.getGlobalBounds().contains(mx, my)) {
        openAdminRoutes(ar, font);
        screen = ADMINROUTES;
    } else if (p.bookingsButton.getGlobalBounds().contains(mx, my)) {
        openBookingsPage(b, true, font);
        screen = MYBOOKINGS;
    } else if (p.reportButton.getGlobalBounds().contains(mx, my)) {
        openReportPage(rp, font);
        screen = ADMINREPORT;
    } else if (p.logoutButton.getGlobalBounds().contains(mx, my)) {
        screen = MAIN;
    }
}

void drawWindow() {
    sf::RenderWindow window(sf::VideoMode(screenWidth, screenHeight), "Online Metro Bus seat reservation system");
    window.setFramerateLimit(30);

    sf::Image icon;
    if (icon.loadFromFile("bus.png")) {
        window.setIcon(icon.getSize().x, icon.getSize().y, icon.getPixelsPtr());
    }

    SCREEN screen = MAIN;

    sf::Texture bg;
    sf::Sprite bgSprite;
    bg.loadFromFile("./background.png");
    bgSprite.setTexture(bg);
    bgSprite.setScale(0.5f, 0.5f);
    bgSprite.setPosition(0, 0);

    if (!tealTex.loadFromFile("./buttons/button_teal.png") || !tealSmallTex.loadFromFile("./buttons/button_teal_small.png") || !redTex.loadFromFile("./buttons/button_red.png")) {
        return;
    }
    if (!redSmallTex.loadFromFile("./buttons/button_red.png")) {
        redSmallTex = redTex;
    }

    sf::Font font;
    if (!font.loadFromFile("arial.ttf")) {
        return;
    }

    MainPage mainpage;
    RegistrationPage registrationPage;
    UserLoginPage userLoginPage;
    AdminLoginPage adminLoginPage;
    PassengerMenuePage passengerMenuePage;
    ViewRoutesPage viewRoutesPage;
    SeatMapPage seatMapPage;
    TicketPage ticketPage;
    BookingsPage bookingsPage;
    AdminMenuPage adminMenuPage;
    AdminRoutesPage adminRoutesPage;
    RouteFormPage routeFormPage;
    ReportPage reportPage;

    setupMainPage(mainpage, font);
    setupRegistrationPage(registrationPage, font);
    setupUserLoginPage(userLoginPage, font);
    setupAdminLoginPage(adminLoginPage, font);
    setupPassengerMenuePage(passengerMenuePage, font);
    setupViewRoutesPage(viewRoutesPage, font);
    setupSeatMapPage(seatMapPage, font);
    setupTicketPage(ticketPage, font);
    setupBookingsPage(bookingsPage, font);
    setupAdminMenuPage(adminMenuPage, font);
    setupAdminRoutesPage(adminRoutesPage, font);
    setupRouteFormPage(routeFormPage, font);
    setupReportPage(reportPage, font);

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();

            if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
                switch (screen) {
                    case MAIN:
                        handelMainPageClick(mainpage, (float)event.mouseButton.x, (float)event.mouseButton.y, screen);
                        break;
                    case REGISTRATION:
                        handleRegistrationClick(registrationPage, userLoginPage, (float)event.mouseButton.x, (float)event.mouseButton.y, screen);
                        break;
                    case LOGINUSER:
                        handleLoginClick(userLoginPage, passengerMenuePage, (float)event.mouseButton.x, (float)event.mouseButton.y, screen);
                        break;
                    case ADMINLOGIN:
                        handleAdminLoginClick(adminLoginPage, (float)event.mouseButton.x, (float)event.mouseButton.y, screen);
                        break;
                    case PASSANGERMENUE:
                        handlePassengerMenueClick(passengerMenuePage, viewRoutesPage, bookingsPage, font, (float)event.mouseButton.x, (float)event.mouseButton.y, screen);
                        break;
                    case VIEWROUTES:
                        handleViewRoutesClick(viewRoutesPage, seatMapPage, (float)event.mouseButton.x, (float)event.mouseButton.y, screen);
                        break;
                    case SEATMAP:
                        handleSeatMapClick(seatMapPage, viewRoutesPage, ticketPage, font, (float)event.mouseButton.x, (float)event.mouseButton.y, screen);
                        break;
                    case TICKET:
                        handleTicketClick(ticketPage, bookingsPage, font, (float)event.mouseButton.x, (float)event.mouseButton.y, screen);
                        break;
                    case MYBOOKINGS:
                        handleBookingsClick(bookingsPage, ticketPage, font, (float)event.mouseButton.x, (float)event.mouseButton.y, screen);
                        break;
                    case ADMINMENU:
                        handleAdminMenuClick(adminMenuPage, adminRoutesPage, bookingsPage, reportPage, font, (float)event.mouseButton.x, (float)event.mouseButton.y, screen);
                        break;
                    case ADMINROUTES:
                        handleAdminRoutesClick(adminRoutesPage, routeFormPage, (float)event.mouseButton.x, (float)event.mouseButton.y, screen);
                        break;
                    case ROUTEFORM:
                        handleRouteFormClick(routeFormPage, adminRoutesPage, font, (float)event.mouseButton.x, (float)event.mouseButton.y, screen);
                        break;
                    case ADMINREPORT:
                        handleReportClick(reportPage, (float)event.mouseButton.x, (float)event.mouseButton.y, screen);
                        break;
                    default:
                        break;
                }
            }

            if (event.type == sf::Event::TextEntered) {
                switch (screen) {
                    case REGISTRATION:
                        handleRegistrationText(registrationPage, event.text.unicode);
                        break;
                    case LOGINUSER:
                        handleLoginText(userLoginPage, event.text.unicode);
                        break;
                    case ADMINLOGIN:
                        handleAdminLoginText(adminLoginPage, event.text.unicode);
                        break;
                    case ROUTEFORM:
                        handleRouteFormText(routeFormPage, event.text.unicode);
                        break;
                    default:
                        break;
                }
            }
        }

        // Convert mouse pixel coordinates to world coordinates once per frame
        sf::Vector2f mousePos = window.mapPixelToCoords(sf::Mouse::getPosition(window));

        window.clear();
        window.draw(bgSprite);
        switch (screen) {
            case MAIN:
                drawMainPage(window, mainpage, mousePos);
                break;
            case REGISTRATION:
                drawRegistrationPage(window, registrationPage, mousePos);
                break;
            case LOGINUSER:
                drawUserLoginPage(window, userLoginPage, mousePos);
                break;
            case ADMINLOGIN:
                drawAdminLoginPage(window, adminLoginPage, mousePos);
                break;
            case PASSANGERMENUE:
                drawPassengerMenuePage(window, passengerMenuePage, mousePos);
                break;
            case VIEWROUTES:
                drawViewRoutesPage(window, viewRoutesPage, mousePos);
                break;
            case SEATMAP:
                drawSeatMapPage(window, seatMapPage, mousePos);
                break;
            case TICKET:
                drawTicketPage(window, ticketPage, mousePos);
                break;
            case MYBOOKINGS:
                drawBookingsPage(window, bookingsPage, mousePos);
                break;
            case ADMINMENU:
                drawAdminMenuPage(window, adminMenuPage, mousePos);
                break;
            case ADMINROUTES:
                drawAdminRoutesPage(window, adminRoutesPage, mousePos);
                break;
            case ROUTEFORM:
                drawRouteFormPage(window, routeFormPage, mousePos);
                break;
            case ADMINREPORT:
                drawReportPage(window, reportPage, mousePos);
                break;
            case EXIT:
                return;
            default:
                break;
        }
        window.display();
    }
}

int main() {
    drawWindow();
    return 0;
}
