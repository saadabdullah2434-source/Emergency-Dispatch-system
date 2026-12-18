#pragma once
#include <SFML/Graphics.hpp>
#include "Patient.h"
#include "Doctor.h"
#include "Queue.h"
#include "AVLTree.h"
#include "HashTable.h"
#include "DoctorBST.h"
#include "Graph.h"

// A simple text input box
struct TextBox
{
    char text[50];
    int len;
    int maxLen;
    bool numbersOnly;
};

class GUI
{
private:
    // the data structures (owned by main)
    Queue& waitingQueue;
    AVLTree& triageBoard;
    HashTable& records;
    DoctorBST& doctors;
    Graph& hospital;
    int& nextId;

    // window and fonts
    sf::RenderWindow window;
    sf::Font font;
    sf::Font fontBold;
    sf::Clock clock;

    // mouse and keyboard state for the current frame
    bool clicked;
    float clickX, clickY;
    float mouseX, mouseY;
    bool enterPressed;
    TextBox* focus;

    // current screen: 0 Check-in, 1 Triage, 2 Search, 3 Route
    int screen;

    // inputs
    TextBox nameBox, ageBox, hrBox, spo2Box, searchBox;
    int selSeverity;
    int selSpec;

    // status message
    char statusMsg[200];
    bool statusError;

    // lists copied from the data structures once per frame
    Patient waitList[30];
    int waitCount;
    Patient ranked[12];
    int rankedCount;
    Doctor docs[20];
    int docCount;

    // last dispatch
    bool haveDispatch;
    char dName[50];
    int dId;
    int dScore;
    char docName[50];
    int docSpec;
    bool docExact;

    // route being shown on the map
    int pathIds[10];
    int pathCount;
    int pathDist;

    // search result
    bool searched;
    bool searchFound;
    int searchedId;
    Patient searchResult;

    // drawing helpers
    bool inside(float px, float py, float x, float y, float w, float h);
    void drawRect(float x, float y, float w, float h, sf::Color fill, sf::Color line, float thick);
    void drawText(const char s[], float x, float y, int size, sf::Color c, bool bold);
    void drawTextRight(const char s[], float rightX, float y, int size, sf::Color c, bool bold);
    void drawTextCentered(const char s[], float x, float y, float w, float h, int size, sf::Color c, bool bold);
    void drawLine(float x1, float y1, float x2, float y2, float thick, sf::Color c);
    void panel(float x, float y, float w, float h, const char title[]);
    bool button(const char label[], float x, float y, float w, float h,
        sf::Color base, sf::Color textColor, bool enabled, bool selected);
    void textBox(TextBox& tb, float x, float y, float w, float h);
    void initBox(TextBox& tb, int maxLen, bool numbersOnly);
    void clearBox(TextBox& tb);
    void typeChar(unsigned int c);
    void setStatus(const char msg[], bool isError);

    // screens
    void drawSidebar();
    void drawStatusBar();
    void drawCheckIn();
    void drawTriage();
    void drawSearch();
    void drawRoute();
    void drawHeader(const char title[], const char subtitle[]);

    // actions
    void refreshLists();
    void saveEverything();
    void doCheckIn();
    void doTriage();
    void doDispatch();
    void doSearch();
    void showRouteTo(int dept);
    void openPatient(int id);

public:
    GUI(Queue& q, AVLTree& a, HashTable& h, DoctorBST& d, Graph& g, int& id);
    bool loadFonts();
    void setScreen(int s);
    void run();
};
