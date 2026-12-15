#include <SFML/Graphics.hpp>
#include<iostream>
#include<string>
#include<fstream>
#include<sstream>
#include<cstdlib>

using namespace std;

//load texture buttons globaly
sf::Texture tealTex, tealSmallTex, redTex;

const int screenWidth = 800;
const int screenHeight = 600;

const string USER_FILE = "users.txt";
const string ADMIN_FILE = "admin.txt";

int currentUserId = 0;
string currentUserName = "";

enum SCREEN {MAIN,REGISTRATION,LOGINUSER,PASSANGERMENUE,ADMINLOGIN,EXIT};
//main page structure
struct MainPage{
    sf::RectangleShape titleBox;
    sf::Text title;
    sf::RectangleShape registerPassengerButton,loginPassengerButton,adminLoginButton,exitButton;
    sf::Text registerPassengerText,loginPassengerText,adminLoginText,exitButtonText;
    sf::Texture busTexture;
    sf::Sprite busSprite,busSprite2;
};

//registration page structure
struct RegistrationPage{
    sf::RectangleShape titleBox;
    sf::Text Title;
    sf::RectangleShape nameField, userNameField, passwordField, registerButton, backButton;
    sf::Text nameFieldText, userNameFieldText, passwordFieldText, registerButtonText, backButtonText;
    string nameValue, userNameValue, passwordValue;
    sf::Text nameValueText, userNameValueText, passwordValueText;
    int activeField;
    sf::Text errorText;
};

//user Login page structure
struct UserLoginPage{
    sf::RectangleShape titleBox,successBox;
    sf::Text Title,sucessMessage;
    sf::RectangleShape userNameField, passwordField, loginButton, backButton;
    sf::Text userNameFieldText, passwordFieldText, loginButtonText, backButtonText;
    string userNameValue, passwordValue;
    sf::Text userNameValueText, passwordValueText;
    int activeField;
    sf::Text errorText;
};

//admin login page structure
struct AdminLoginPage{
    sf::RectangleShape titleBox;
    sf::Text Title;
    sf::RectangleShape passwordField, loginButton, backButton;
    sf::Text passwordFieldText, loginButtonText, backButtonText;
    string passwordValue;
    sf::Text passwordValueText;
    int activeField;
    sf::Text errorText;
};

//structure f passenger menue
struct PassengerMenuePage{
    sf::RectangleShape titleBox;
    sf::Text title,welcomeMessage;
    sf::RectangleShape viewRoutesButton,myBookingsButton,logoutButton;
    sf::Text viewRoutesText,myBookingsText,logoutText;
};

//sucess message
void  displaySucessLogin(UserLoginPage &p,string message){
    p.successBox.setSize(sf::Vector2f(screenWidth,50));
    p.successBox.setFillColor(sf::Color(0x80ED99ff));
    float y = screenHeight-p.successBox.getLocalBounds().height;
    p.successBox.setPosition(0,y);

    p.sucessMessage.setString(message);
    p.sucessMessage.setColor(sf::Color(0x0D1B2Aff));
    float x = (screenWidth-(p.sucessMessage.getLocalBounds().width))/2;
    p.sucessMessage.setPosition(x,screenHeight-40);
}

//Chnage bus position to animate it
void changeBusPosition(MainPage &mainpage){
    float x = mainpage.busSprite.getPosition().x;
    if(!(x<-(mainpage.busSprite.getLocalBounds().width))){
        x-=4;
    }
    else{
        x=screenWidth;
    }
    float x2 = mainpage.busSprite2.getPosition().x;
    if(!(x2>screenWidth+mainpage.busSprite2.getLocalBounds().width)){
        x2 += 4;
    }
    else{
        x2=0;
    }
    mainpage.busSprite.setPosition(x,100.0f);
    mainpage.busSprite2.setPosition(x2,520.0f);
}

//set button text to center
void setTextCenterButton(sf::Text &text, const sf::RectangleShape &button){
    sf::FloatRect tb = text.getLocalBounds();
    sf::Vector2f pos = button.getPosition();
    sf::Vector2f size = button.getSize();

    float x = pos.x + (size.x - tb.width) / 2 - tb.left;
    float y = pos.y + (size.y - tb.height) / 2 - tb.top;
    text.setPosition(x, y);
}

//setup buttons to display
void setupButton(sf::RectangleShape &btn, sf::Text &text, sf::Font &font,
                 string label, float x, float y, float width = 250,
                 const sf::Texture *img = &tealTex)
{
    if (width < 250 && img == &tealTex)
        img = &tealSmallTex;

    btn.setSize(sf::Vector2f(width, 50));
    btn.setPosition(x, y);
    btn.setTexture(img);
    btn.setFillColor(sf::Color::White);

    text.setFont(font);
    text.setString(label);
    text.setCharacterSize(22);
    text.setFillColor(sf::Color::White);
    setTextCenterButton(text, btn);
}

//handel main page click
void handelMainPageClick(MainPage &p, float mx, float my,SCREEN &screen){
    if(p.registerPassengerButton.getGlobalBounds().contains(mx, my)){
        screen = REGISTRATION;
    }
    else if(p.loginPassengerButton.getGlobalBounds().contains(mx, my)){
        screen = LOGINUSER;
    }
    else if(p.adminLoginButton.getGlobalBounds().contains(mx, my)){
        screen = ADMINLOGIN;
    }
    else if(p.exitButton.getGlobalBounds().contains(mx, my)){
        screen = EXIT;
    }
}

//setup stucture of main page
void setupMainPage(MainPage &mainpage, sf::Font &font){
    //title box
    mainpage.titleBox.setSize(sf::Vector2f(screenWidth,50.0f));
    mainpage.titleBox.setFillColor(sf::Color(0x09193Eff));
    mainpage.titleBox.setPosition(0,0);
    mainpage.title.setFont(font);
    mainpage.title.setString("Online Metro Bus Seat Reservation System");
    mainpage.title.setCharacterSize(25);
    mainpage.title.setFillColor(sf::Color::White);
    setTextCenterButton(mainpage.title,mainpage.titleBox);

    //load bus sprite
    mainpage.busTexture.loadFromFile("./bus.png");
    mainpage.busSprite.setTexture(mainpage.busTexture);
    mainpage.busSprite.setScale(0.3f,0.3f);
    float busPosition = screenWidth;
    mainpage.busSprite.setPosition(busPosition,100.0f);
    //2nd bus
    mainpage.busSprite2.setTexture(mainpage.busTexture);
    mainpage.busSprite2.setScale(-0.3f,0.3f);
    float busPosition2 = 0;
    mainpage.busSprite2.setPosition(busPosition2,520.0f);

    float XposButton = (screenWidth-250.0f)/2;
    setupButton(mainpage.registerPassengerButton,mainpage.registerPassengerText,font,"Register as passenger",XposButton,200);
    setupButton(mainpage.loginPassengerButton,mainpage.loginPassengerText,font,"Login as passenger",XposButton,280);
    setupButton(mainpage.adminLoginButton,mainpage.adminLoginText,font,"Admin Login",XposButton,360);
    setupButton(mainpage.exitButton,mainpage.exitButtonText,font,"Exit",XposButton,440);
}

//draw mainpage components
void drawMainPage(sf::RenderWindow &window,MainPage &mainpage){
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
    window.draw((mainpage.busSprite));
    window.draw(mainpage.busSprite2);
}

//create input fields
void createInputField(sf::RectangleShape &btn,sf::Text &text,sf::Font &font,const string label,float x , float y){
    btn.setSize(sf::Vector2f(250,50));
    btn.setFillColor(sf::Color::White);
    btn.setPosition(x,y);
    text.setPosition(x,y-text.getLocalBounds().height-text.getLocalBounds().top-20);
    text.setFont(font);
    text.setString(label);
    text.setCharacterSize(15);
    text.setFillColor(sf::Color::White);
}

//display error
void  displayError(RegistrationPage &p,string error){
    p.errorText.setString(error);
    float x = (screenWidth-(p.errorText.getLocalBounds().width))/2;
    p.errorText.setPosition(x,100);
}

//setup the text which appears as value in input boxes field
void setupValueText(sf::Text &text, sf::Font &font, sf::RectangleShape &field){
    text.setFont(font);
    text.setString("");
    text.setCharacterSize(20);
    text.setColor(sf::Color::Black);
    text.setPosition(field.getPosition().x +10,field.getPosition().y+10);
}

//Check if username already exist
bool usernameExist(const string &username){
    ifstream file(USER_FILE);
    if(!file.is_open()){
        return false;
    }

    string line;

    while(getline(file,line)){
        istringstream iss(line);
        string id,name, user;

        getline(iss, id, ',');
        getline(iss, name, ',');
        getline(iss, user, ',');

        if(user == username){
            file.close();
            return true;
        }

    }
        file.close();
        return false;
}

//function to set the next user id
int getNextUserId(){
    ifstream file(USER_FILE);
    int maxId = 100;
    if(!file.is_open()){
        return maxId + 1;
    }
    string line;

    while(getline(file,line)){
        istringstream iss(line);
        string idText;
        getline(iss,idText,',');
        int id = atoi(idText.c_str());
        maxId = (id>maxId)?id:maxId;
    }

    file.close();
    return maxId+1;
}

//Register user function which save the user info
int registerUser(const string &name, const string &username, const string &password){
    if(usernameExist(username)){
        return false;
    }
    int id = getNextUserId();
    ofstream file(USER_FILE,ios::app);
    if(!file.is_open()){
        throw runtime_error("File cannot be opened");
    }
    file<<id<<","<<name<<","<<username<<","<<password<<endl;
    file.close();
    return true;
}

//This function checks which box on registration page clicked and set the value of active box so that we highlight the box and the text is entered in the selected box
void handleRegistrationClick(RegistrationPage &p, UserLoginPage &loginPage, float mx, float my,SCREEN &screen){
    if(p.nameField.getGlobalBounds().contains(mx, my)){
            p.activeField = 0;
    }
    else if(p.userNameField.getGlobalBounds().contains(mx, my)){
        p.activeField = 1;
    }
    else if(p.passwordField.getGlobalBounds().contains(mx, my)){
        p.activeField = 2;
    }
    else if(p.registerButton.getGlobalBounds().contains(mx,my)){
        if(p.nameValue == "" || p.userNameValue == "" || p.passwordValue == " "){
            displayError(p,"All fields are required");
        }
        else if(p.passwordValue.length() < 4){
            displayError(p,"Password length must be greater than or equal to 4");
        }
        else{
            try{
                if(registerUser(p.nameValue, p.userNameValue, p.passwordValue)){
                    displayError(p,"");
                    p.nameValue = "";
                    p.userNameValue = "";
                    p.passwordValue = "";
                    p.nameValueText.setString("");
                    p.userNameValueText.setString("");
                    p.passwordValueText.setString("");
                    displaySucessLogin(loginPage,"Registration successful");
                    screen = LOGINUSER;
                }
                else{
                    displayError(p,"User name already exist.");
                    p.userNameValue = "";
                    p.userNameValueText.setString("");
                }
            }
            catch(const runtime_error &error){
                displayError(p,error.what());
            }

        }
    }
    else if(p.backButton.getGlobalBounds().contains(mx, my)){
        screen = MAIN;
    }
    else{
        p.activeField = -1;
    }
}

//Write the text in the selected field
void handleRegistrationText(RegistrationPage &p, unsigned int ch){
    if (p.activeField < 0){
        return;
    }

    string &s = (p.activeField == 0) ? p.nameValue : (p.activeField == 1) ? p.userNameValue : p.passwordValue;

    if (ch == 8)
    {
        if (!s.empty()){
            s.pop_back(); //backspace
        }
    }
    else if (ch >= 32 && ch < 127 && s.size() < 20){
        if (p.activeField == 1 && ch == ' '){
            return;
        }
        s += (char)ch;
    }

    p.nameValueText.setString(p.nameValue);
    p.userNameValueText.setString(p.userNameValue);
    p.passwordValueText.setString(string(p.passwordValue.size(), '*'));
}

//setup registration page structure
void setupRegistrationPage(RegistrationPage &registrationPage, sf::Font &font){
    //Set up title
    registrationPage.titleBox.setSize(sf::Vector2f(screenWidth,50.0f));
    registrationPage.titleBox.setFillColor(sf::Color(0x09193Eff));
    registrationPage.titleBox.setPosition(0,0);
    registrationPage.Title.setFont(font);
    registrationPage.Title.setString("Register As a passenger");
    registrationPage.Title.setCharacterSize(25);
    registrationPage.Title.setFillColor(sf::Color::White);
    setTextCenterButton(registrationPage.Title,registrationPage.titleBox);

    //setup error message
    registrationPage.errorText.setFont(font);
    registrationPage.errorText.setString("");
    registrationPage.errorText.setCharacterSize(18);
    registrationPage.errorText.setFillColor(sf::Color(255, 90, 90));
    registrationPage.errorText.setPosition(0, 100);

    //setup the input fields and buttons

    //Name field
    float XposButton = (screenWidth-250.0f)/2;
    createInputField(registrationPage.nameField,registrationPage.nameFieldText,font,"Name:",XposButton , 200);
    createInputField(registrationPage.userNameField,registrationPage.userNameFieldText,font,"Username(no spaces):",XposButton , 280);
    createInputField(registrationPage.passwordField,registrationPage.passwordFieldText,font,"Password( minimum 4 characters):",XposButton , 360);
    setupButton(registrationPage.registerButton,registrationPage.registerButtonText,font,"Register",XposButton,440,100);
    XposButton = XposButton + registrationPage.registerButton.getLocalBounds().width+40;
    setupButton(registrationPage.backButton,registrationPage.backButtonText,font,"Back",XposButton,440,100);

    //setup input field text
    setupValueText(registrationPage.nameValueText,font,registrationPage.nameField);
    setupValueText(registrationPage.userNameValueText, font, registrationPage.userNameField);
    setupValueText(registrationPage.passwordValueText, font, registrationPage.passwordField);
    registrationPage.activeField = -1;


}

//draw registration page
void drawRegistrationPage(sf::RenderWindow &window,RegistrationPage &registrationPage){
    //highlighjting the active field
    sf::RectangleShape *fields[3] = { &registrationPage.nameField,
                                      &registrationPage.userNameField,
                                      &registrationPage.passwordField };
    for (int i = 0; i < 3; i++)
    {
        fields[i]->setOutlineThickness(2);
        fields[i]->setOutlineColor(i == registrationPage.activeField ? sf::Color(50, 110, 180): sf::Color(150, 150, 150));
    }

    //draw all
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

//login page error handel
void  displayErrorLogin(UserLoginPage &p,string error){
    p.errorText.setString(error);
    float x = (screenWidth-(p.errorText.getLocalBounds().width))/2;
    p.errorText.setPosition(x,100);
}

//check user name and passsword
int checkCredidentialsUser(string username, string password){
    fstream file("users.txt");
    if(!file.is_open()){
        return false;
    }
    string line;
    while(getline(file,line)){
        istringstream iss(line);
        string id,name, user,pass;

        getline(iss, id, ',');
        getline(iss, name, ',');
        getline(iss, user, ',');
        getline(iss, pass, '\0');
        if(user == username && pass == password){
            file.close();
            return atoi(id.c_str());
        }
    }
    file.close();
    return false;
}

//login handel of user
int loginUser(const string username, const string password){
    if(!usernameExist(username)){
        return false;
    }
    return checkCredidentialsUser(username,password);
}

//get current user's name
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
    return ""; // user not found
}

//handel login page click
void handleLoginClick(UserLoginPage &p, PassengerMenuePage &passengerPage,float mx, float my,SCREEN &screen){
    if(p.userNameField.getGlobalBounds().contains(mx, my)){
        p.activeField = 0;
    }
    else if(p.passwordField.getGlobalBounds().contains(mx, my)){
        p.activeField = 1;
    }
    else if(p.loginButton.getGlobalBounds().contains(mx,my)){
        if(p.userNameValue == "" || p.passwordValue == " "){
            displayErrorLogin(p,"All fields are required");
        }
        else if(p.passwordValue.length() < 4){
            displayErrorLogin(p,"Password length must be greater than or equal to 4");
        }
        else{
            try{
                if(loginUser(p.userNameValue, p.passwordValue)){
                    currentUserId = loginUser(p.userNameValue,p.passwordValue);
                    currentUserName = getCurrentUserName(currentUserId);
                    passengerPage.welcomeMessage.setString("Welcome,"+currentUserName);
                    displayErrorLogin(p,"");
                    p.userNameValue = "";
                    p.passwordValue = "";
                    p.userNameValueText.setString("");
                    p.passwordValueText.setString("");
                    screen = PASSANGERMENUE;
                }
                else{
                    displayErrorLogin(p,"Invalid credidentials!");
                    p.userNameValue = "";
                    p.userNameValueText.setString("");
                    p.passwordValue = "";
                    p.passwordValueText.setString("");
                }
            }
            catch(const runtime_error &error){
                displayErrorLogin(p,error.what());
            }

        }
    }
    else if(p.backButton.getGlobalBounds().contains(mx,my)){
        screen = MAIN;
    }
    else{
        p.activeField = -1;
    }
}

//handel login page text input
void handleLoginText(UserLoginPage &p, unsigned int ch){
    if (p.activeField < 0){
        return;
    }

    string &s = (p.activeField == 0) ? p.userNameValue : p.passwordValue;

    if (ch == 8)
    {
        if (!s.empty()){
            s.pop_back(); //backspace
        }
    }
    else if (ch >= 32 && ch < 127 && s.size() < 20){
        if (p.activeField == 0 && ch == ' '){
            return;
        }
        s += (char)ch;
    }

    p.userNameValueText.setString(p.userNameValue);
    p.passwordValueText.setString(string(p.passwordValue.size(), '*'));
}

//setup user login page
void setupUserLoginPage(UserLoginPage &page, sf::Font &font){
    //Set up title
    page.titleBox.setSize(sf::Vector2f(screenWidth,50.0f));
    page.titleBox.setFillColor(sf::Color(0x09193Eff));
    page.titleBox.setPosition(0,0);
    page.Title.setFont(font);
    page.Title.setString("Login As a passenger");
    page.Title.setCharacterSize(25);
    page.Title.setFillColor(sf::Color::White);
    setTextCenterButton(page.Title,page.titleBox);

    //setup error message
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

    //setup the input fields and buttons

    //Name field
    float XposButton = (screenWidth-250.0f)/2;
    createInputField(page.userNameField,page.userNameFieldText,font,"User Name :",XposButton , 200);
    createInputField(page.passwordField,page.passwordFieldText,font,"Password :",XposButton , 280);
    setupButton(page.loginButton,page.loginButtonText,font,"Login",XposButton,360,100);
    XposButton = XposButton + page.loginButton.getLocalBounds().width+40;
    setupButton(page.backButton,page.backButtonText,font,"Back",XposButton,360,100);

    //setup input field text
    setupValueText(page.userNameValueText, font, page.userNameField);
    setupValueText(page.passwordValueText, font, page.passwordField);
    page.activeField = -1;
}

//draw user login page
void drawUserLoginPage(sf::RenderWindow &window,UserLoginPage &page){
    //highlighjting the active field
    sf::RectangleShape *fields[2] = {&page.userNameField,
                                      &page.passwordField };
    for (int i = 0; i < 2; i++)
    {
        fields[i]->setOutlineThickness(4);
        fields[i]->setOutlineColor(i == page.activeField ? sf::Color(50, 110, 180): sf::Color(150, 150, 150));
    }

    //draw all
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

//login handel of Admin

void  displayErrorAdmin(AdminLoginPage &p,string error){
    p.errorText.setString(error);
    float x = (screenWidth-(p.errorText.getLocalBounds().width))/2;
    p.errorText.setPosition(x,100);
}

//check passsword
int checkCredidentialsAdmin(string password){
    fstream file("admin.txt");
    if(!file.is_open()){
        return false;
    }
    string line;
    while(getline(file,line)){
        istringstream iss(line);
        string pass;

        getline(iss, pass, '\0');
        if(pass == password){
            file.close();
            return true;
        }
    }
    file.close();
    return false;
}

//handel Admin page click
void handleAdminLoginClick(AdminLoginPage &p, float mx, float my,SCREEN &screen){
    if(p.passwordField.getGlobalBounds().contains(mx, my)){
        p.activeField = 1;
    }
    else if(p.loginButton.getGlobalBounds().contains(mx,my)){
        if(p.passwordValue == " "){
            displayErrorAdmin(p,"Please Input Password!");
        }
        else if(p.passwordValue.length() < 4){
            displayErrorAdmin(p,"Password length must be greater than or equal to 4");
        }
        else{
            try{
                if(checkCredidentialsAdmin(p.passwordValue)){
                    displayErrorAdmin(p,"login succesfull");
                    p.passwordValue = "";
                    p.passwordValueText.setString("");
                }
                else{
                    displayErrorAdmin(p,"Invalid credidentials!");
                    p.passwordValue = "";
                    p.passwordValueText.setString("");
                }
            }
            catch(const runtime_error &error){
                displayErrorAdmin(p,error.what());
            }

        }
    }
    else if(p.backButton.getGlobalBounds().contains(mx,my)){
        screen = MAIN;
    }
    else{
        p.activeField = -1;
    }
}

//handel login page text input
void handleAdminLoginText(AdminLoginPage &p, unsigned int ch){
    if (p.activeField < 0){
        return;
    }

    string &s = (p.activeField == 0) ? p.passwordValue : p.passwordValue;

    if (ch == 8)
    {
        if (!s.empty()){
            s.pop_back(); //backspace
        }
    }
    else if (ch >= 32 && ch < 127 && s.size() < 20){
        if (p.activeField == 0 && ch == ' '){
            return;
        }
        s += (char)ch;
    }
    p.passwordValueText.setString(string(p.passwordValue.size(), '*'));
}

//setup Admin login page
void setupAdminLoginPage(AdminLoginPage &page, sf::Font &font){
    //Set up title
    page.titleBox.setSize(sf::Vector2f(screenWidth,50.0f));
    page.titleBox.setFillColor(sf::Color(0x09193Eff));
    page.titleBox.setPosition(0,0);
    page.Title.setFont(font);
    page.Title.setString("Login As a Admin");
    page.Title.setCharacterSize(25);
    page.Title.setFillColor(sf::Color::White);
    setTextCenterButton(page.Title,page.titleBox);

    //setup error message
    page.errorText.setFont(font);
    page.errorText.setString("");
    page.errorText.setCharacterSize(18);
    page.errorText.setFillColor(sf::Color(255, 90, 90));
    page.errorText.setPosition(0, 100);

    //setup the input fields and buttons

    //Name field
    float XposButton = (screenWidth-250.0f)/2;
    createInputField(page.passwordField,page.passwordFieldText,font,"Password :",XposButton , 280);
    setupButton(page.loginButton,page.loginButtonText,font,"Login",XposButton,360,100);
    XposButton = XposButton + page.loginButton.getLocalBounds().width+40;
    setupButton(page.backButton,page.backButtonText,font,"Back",XposButton,360,100);

    //setup input field text
    setupValueText(page.passwordValueText, font, page.passwordField);
    page.activeField = -1;
}

void drawAdminLoginPage(sf::RenderWindow &window,AdminLoginPage &page){
    //highlighjting the active field
    sf::RectangleShape *fields[1] = {&page.passwordField };
    for (int i = 0; i < 1; i++)
    {
        fields[i]->setOutlineThickness(2);
        fields[i]->setOutlineColor(i == page.activeField ? sf::Color(50, 110, 180): sf::Color(150, 150, 150));
    }

    //draw all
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

//setup user menue page
void setupPassengerMenuePage(PassengerMenuePage &p, sf::Font &font) {
    // title box
    p.titleBox.setSize(sf::Vector2f(screenWidth, 50));
    p.titleBox.setFillColor(sf::Color(0x09193Eff));
    p.titleBox.setPosition(0, 0);

    // title
    p.title.setFont(font);
    p.title.setString("Passenger Dashboard");
    p.title.setCharacterSize(25);
    p.title.setFillColor(sf::Color::White);
    setTextCenterButton(p.title, p.titleBox);

    // welcome message
    p.welcomeMessage.setFont(font);
    p.welcomeMessage.setString("Welcome, Passenger!");
    p.welcomeMessage.setCharacterSize(30);
    p.welcomeMessage.setFillColor(sf::Color::White);
    p.welcomeMessage.setPosition(30,120);

    // buttons
    float XposButton = (screenWidth - 250.0f) / 2;

    setupButton(p.viewRoutesButton, p.viewRoutesText, font,"View Routes", XposButton, 220);
    setupButton(p.myBookingsButton, p.myBookingsText, font,"My Bookings", XposButton, 310);
    setupButton(p.logoutButton, p.logoutText, font,"Logout", XposButton, 400, 250);
}

//draw passsenger menue page
void drawPassengerMenuePage(sf::RenderWindow &window,PassengerMenuePage &p) {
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

//handel passenger menue click

void handlePassengerMenueClick(PassengerMenuePage &p,float mx, float my,SCREEN &screen) {
    if (p.viewRoutesButton.getGlobalBounds().contains(mx, my)) {
        // screen = VIEWROUTES; // Add when routes page is ready
    }
    else if (p.myBookingsButton.getGlobalBounds().contains(mx, my)) {
        // screen = MYBOOKINGS; // Add when bookings page is ready
    }
    else if (p.logoutButton.getGlobalBounds().contains(mx, my)) {
        currentUserId = 0;
        currentUserName ="";
        screen = MAIN;
    }
}

//Draw the main window
void drawWindow(){
    //main window setup
    sf::RenderWindow window(sf::VideoMode(screenWidth,screenHeight), "Online Metro Bus seat reservation system");
    window.setFramerateLimit(30);

    sf::Image icon;
    if (icon.loadFromFile("bus.png")) {
        window.setIcon(icon.getSize().x, icon.getSize().y, icon.getPixelsPtr());
    }

    //set screen state
    SCREEN screen = MAIN;

    //Draw a main rectangle which contains the name of system
    sf::RectangleShape titleRectangle(sf::Vector2f(screenWidth,50.0f));
    titleRectangle.setFillColor(sf::Color(100, 207, 191));
    titleRectangle.setPosition(0.f, 0.f);

    //load background
    sf::Texture bg;
    sf::Sprite bgSprite;
    bg.loadFromFile("./background.png");
    bgSprite.setTexture(bg);
    bgSprite.setScale(0.5f,0.5f);
    bgSprite.setPosition(0,0);

    //load buttons
    if (!tealTex.loadFromFile("./buttons/button_teal.png") || !tealSmallTex.loadFromFile("./buttons/button_teal_small.png") || !redTex.loadFromFile("./buttons/button_red.png")){
        return;
    }

    //Title
    sf::Font font;
    if (!font.loadFromFile("arial.ttf")){
        return;
    }

    //create a main page structure
    MainPage mainpage;
    RegistrationPage registrationPage;
    UserLoginPage userLoginPage;
    AdminLoginPage adminLoginPage;
    PassengerMenuePage passengerMenuePage;

    setupMainPage(mainpage,font);
    setupRegistrationPage(registrationPage,font);
    setupUserLoginPage(userLoginPage,font);
    setupAdminLoginPage(adminLoginPage,font);
    setupPassengerMenuePage(passengerMenuePage,font);

    //main loop
    while (window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                window.close();

            if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left){
                    switch(screen){
                        case MAIN:
                            handelMainPageClick(mainpage, (float)event.mouseButton.x, (float)event.mouseButton.y,screen);
                            break;
                        case REGISTRATION:
                            handleRegistrationClick(registrationPage, userLoginPage , (float)event.mouseButton.x, (float)event.mouseButton.y,screen);
                            break;
                        case LOGINUSER:
                            handleLoginClick(userLoginPage,passengerMenuePage ,(float)event.mouseButton.x, (float)event.mouseButton.y,screen);
                            break;
                        case ADMINLOGIN:
                            handleAdminLoginClick(adminLoginPage,(float)event.mouseButton.x, (float)event.mouseButton.y,screen);
                         case PASSANGERMENUE:
                            handlePassengerMenueClick(passengerMenuePage,(float)event.mouseButton.x, (float)event.mouseButton.y,screen);
                        default:
                            break;
                    }
            }

            if (event.type == sf::Event::TextEntered){
                    switch(screen){
                        case REGISTRATION:
                            handleRegistrationText(registrationPage, event.text.unicode);
                            break;
                        case LOGINUSER:
                            handleLoginText(userLoginPage, event.text.unicode);
                            break;
                        case ADMINLOGIN:
                            handleAdminLoginText(adminLoginPage,event.text.unicode);
                        default:
                            break;
                    }
            }
        }
        //set screen color
        window.clear();
        // draw
        window.draw(bgSprite);
        switch(screen){
            case MAIN:
                drawMainPage(window,mainpage);
                break;
            case REGISTRATION:
                drawRegistrationPage(window,registrationPage);
                break;
            case LOGINUSER:
                drawUserLoginPage(window,userLoginPage);
                break;
            case ADMINLOGIN:
                drawAdminLoginPage(window,adminLoginPage);
                break;
            case PASSANGERMENUE:
                drawPassengerMenuePage(window,passengerMenuePage);
                break;
            case EXIT:
                return;
            default:
                break;
        }
        window.display();
    }
}

int main()
{
    drawWindow();
    return 0;
}
