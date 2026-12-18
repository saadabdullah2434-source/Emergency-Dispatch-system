#include "GUI.h"
#include "Utils.h"
#include "FileManager.h"
#include <fstream>
#include <iostream>
#include <cmath>
#include <cstdint>
#include <optional>
using namespace std;

// ---------- colours (warm greys, red and amber - no blue or purple) ----------
static const sf::Color COL_BG(240, 236, 228);
static const sf::Color COL_PANEL(252, 250, 245);
static const sf::Color COL_STRIP(226, 218, 204);
static const sf::Color COL_BORDER(190, 181, 167);
static const sf::Color COL_SIDEBAR(48, 43, 40);
static const sf::Color COL_SIDE_HOVER(68, 61, 56);
static const sf::Color COL_TEXT(42, 38, 35);
static const sf::Color COL_MUTED(122, 114, 105);
static const sf::Color COL_RED(188, 46, 38);
static const sf::Color COL_GREEN(72, 128, 70);
static const sf::Color COL_AMBER(214, 150, 40);
static const sf::Color COL_WHITE(255, 255, 255);
static const sf::Color COL_LIGHT(236, 230, 218);
static const sf::Color COL_ROW(246, 242, 234);
static const sf::Color COL_TOPROW(246, 224, 216);

static bool handCursor = false;     // true when the mouse is over something clickable
static sf::Clock statusClock;       // used to flash the status bar

static sf::Color severityColor(int s)
{
    if (s == 1) return sf::Color(96, 140, 80);
    if (s == 2) return sf::Color(160, 156, 62);
    if (s == 3) return sf::Color(222, 166, 40);
    if (s == 4) return sf::Color(222, 110, 40);
    return sf::Color(188, 46, 38);
}

static sf::Color shade(sf::Color c, int d)
{
    int r = c.r - d;
    int g = c.g - d;
    int b = c.b - d;
    if (r < 0) r = 0;
    if (g < 0) g = 0;
    if (b < 0) b = 0;
    return sf::Color((std::uint8_t)r, (std::uint8_t)g, (std::uint8_t)b);
}

// positions of the departments on the Route screen (index = department id)
static const float NODE_X[7] = { 320, 520, 780, 800, 1010, 1010, 520 };
static const float NODE_Y[7] = { 420, 260, 215, 470, 580, 260, 580 };

// ---------- setup ----------
GUI::GUI(Queue& q, AVLTree& a, HashTable& h, DoctorBST& d, Graph& g, int& id)
    : waitingQueue(q), triageBoard(a), records(h), doctors(d), hospital(g), nextId(id),
    window(sf::VideoMode({ 1280u, 720u }), "Emergency Dispatch System",
        sf::Style::Titlebar | sf::Style::Close)
{
    window.setFramerateLimit(60);
    clicked = false;
    clickX = clickY = mouseX = mouseY = 0;
    enterPressed = false;
    focus = NULL;
    screen = 0;

    initBox(nameBox, 40, false);
    initBox(ageBox, 3, true);
    initBox(hrBox, 3, true);
    initBox(spo2Box, 3, true);
    initBox(searchBox, 6, true);
    selSeverity = 0;
    selSpec = 0;

    copyText(statusMsg, "Ready.", 200);
    statusError = false;

    waitCount = rankedCount = docCount = 0;
    haveDispatch = false;
    dName[0] = '\0';
    docName[0] = '\0';
    dId = dScore = docSpec = 0;
    docExact = true;
    pathCount = 0;
    pathDist = 0;
    searched = false;
    searchFound = false;
    searchedId = 0;
}

bool GUI::loadFonts()
{
    if (!font.openFromFile("C:/Users/User/source/repos/DS_Project/DS_Project/font.ttf"))
        if (!font.openFromFile("C:/Windows/Fonts/arial.ttf"))
            return false;
    if (!fontBold.openFromFile("C:/Users/User/source/repos/DS_Project/DS_Project/fontbold.ttf"))
        if (!fontBold.openFromFile("C:/Windows/Fonts/arialbd.ttf"))
            fontBold = font;
    return true;
}

void GUI::setScreen(int s)
{
    screen = s;
}

void GUI::initBox(TextBox& tb, int maxLen, bool numbersOnly)
{
    tb.text[0] = '\0';
    tb.len = 0;
    tb.maxLen = maxLen;
    tb.numbersOnly = numbersOnly;
}

void GUI::clearBox(TextBox& tb)
{
    tb.text[0] = '\0';
    tb.len = 0;
}

void GUI::setStatus(const char msg[], bool isError)
{
    copyText(statusMsg, msg, 200);
    statusError = isError;
    statusClock.restart();
}

// jump to the Search screen showing this patient
void GUI::openPatient(int id)
{
    searchBox.text[0] = '\0';
    appendNumber(searchBox.text, id, 50);
    searchBox.len = 0;
    while (searchBox.text[searchBox.len] != '\0')
        searchBox.len++;
    screen = 2;
    focus = NULL;
    doSearch();
}

// ---------- drawing helpers ----------
bool GUI::inside(float px, float py, float x, float y, float w, float h)
{
    return px >= x && px <= x + w && py >= y && py <= y + h;
}

void GUI::drawRect(float x, float y, float w, float h, sf::Color fill, sf::Color line, float thick)
{
    sf::RectangleShape r(sf::Vector2f(w, h));
    r.setPosition({ x, y });
    r.setFillColor(fill);
    if (thick > 0)
    {
        r.setOutlineColor(line);
        r.setOutlineThickness(-thick);
    }
    window.draw(r);
}

void GUI::drawText(const char s[], float x, float y, int size, sf::Color c, bool bold)
{
    sf::Text t(bold ? fontBold : font);
    t.setString(s);
    t.setCharacterSize((unsigned int)size);
    t.setFillColor(c);
    t.setPosition({ x, y });
    window.draw(t);
}

void GUI::drawTextRight(const char s[], float rightX, float y, int size, sf::Color c, bool bold)
{
    sf::Text t(bold ? fontBold : font);
    t.setString(s);
    t.setCharacterSize((unsigned int)size);
    t.setFillColor(c);
    sf::FloatRect b = t.getLocalBounds();
    t.setPosition({ rightX - b.size.x - b.position.x, y });
    window.draw(t);
}

void GUI::drawTextCentered(const char s[], float x, float y, float w, float h, int size,
    sf::Color c, bool bold)
{
    sf::Text t(bold ? fontBold : font);
    t.setString(s);
    t.setCharacterSize((unsigned int)size);
    t.setFillColor(c);
    sf::FloatRect b = t.getLocalBounds();
    t.setPosition({ x + (w - b.size.x) / 2 - b.position.x, y + (h - b.size.y) / 2 - b.position.y });
    window.draw(t);
}

void GUI::drawLine(float x1, float y1, float x2, float y2, float thick, sf::Color c)
{
    float dx = x2 - x1;
    float dy = y2 - y1;
    float length = sqrt(dx * dx + dy * dy);
    float angle = atan2(dy, dx) * 180.0f / 3.14159265f;
    sf::RectangleShape r(sf::Vector2f(length, thick));
    r.setOrigin({ 0, thick / 2 });
    r.setPosition({ x1, y1 });
    r.setRotation(sf::degrees(angle));
    r.setFillColor(c);
    window.draw(r);
}

void GUI::panel(float x, float y, float w, float h, const char title[])
{
    drawRect(x, y, w, h, COL_PANEL, COL_BORDER, 1);
    drawRect(x, y, w, 32, COL_STRIP, COL_BORDER, 1);
    drawRect(x, y, 5, 32, COL_RED, COL_RED, 0);
    drawText(title, x + 16, y + 6, 16, COL_TEXT, true);
}

bool GUI::button(const char label[], float x, float y, float w, float h,
    sf::Color base, sf::Color textColor, bool enabled, bool selected)
{
    bool hover = inside(mouseX, mouseY, x, y, w, h);
    sf::Color fill = base;
    if (!enabled)
        fill = sf::Color(214, 208, 198);
    else if (hover && !selected)
        fill = shade(base, 18);
    if (hover && enabled)
        handCursor = true;

    if (selected)
        drawRect(x, y, w, h, fill, COL_TEXT, 3);
    else
        drawRect(x, y, w, h, fill, COL_BORDER, 1);

    sf::Color tc = enabled ? textColor : sf::Color(150, 143, 134);
    drawTextCentered(label, x, y, w, h, 16, tc, true);

    if (enabled && clicked && inside(clickX, clickY, x, y, w, h))
    {
        clicked = false;
        return true;
    }
    return false;
}

void GUI::textBox(TextBox& tb, float x, float y, float w, float h)
{
    if (clicked && inside(clickX, clickY, x, y, w, h))
    {
        focus = &tb;
        clicked = false;
    }
    bool active = (focus == &tb);
    drawRect(x, y, w, h, COL_WHITE, active ? COL_RED : COL_BORDER, active ? 2 : 1);

    char shown[60];
    copyText(shown, tb.text, 60);
    bool blink = ((int)(clock.getElapsedTime().asSeconds() * 2)) % 2 == 0;
    if (active && blink)
        appendText(shown, "|", 60);
    drawText(shown, x + 8, y + (h - 20) / 2 - 2, 18, COL_TEXT, false);
}

void GUI::typeChar(unsigned int c)
{
    if (focus == NULL)
        return;
    if (c == 8)   // backspace
    {
        if (focus->len > 0)
        {
            focus->len--;
            focus->text[focus->len] = '\0';
        }
    }
    else if (c >= 32 && c < 127)
    {
        if (focus->numbersOnly && (c < '0' || c > '9'))
            return;
        if (focus->len < focus->maxLen)
        {
            focus->text[focus->len] = (char)c;
            focus->len++;
            focus->text[focus->len] = '\0';
        }
    }
}

// ---------- shared parts of every screen ----------
void GUI::drawHeader(const char title[], const char subtitle[])
{
    drawText(title, 220, 14, 28, COL_TEXT, true);
    drawText(subtitle, 222, 50, 14, COL_MUTED, false);
}

void GUI::drawSidebar()
{
    drawRect(0, 0, 200, 760, COL_SIDEBAR, COL_SIDEBAR, 0);
    drawRect(0, 0, 200, 86, COL_RED, COL_RED, 0);
    drawText("EMERGENCY", 20, 14, 24, COL_WHITE, true);
    drawText("DISPATCH", 20, 42, 24, COL_WHITE, true);

    const char* names[4] = { "Check-in", "Triage", "Search", "Route" };
    for (int i = 0; i < 4; i++)
    {
        float y = 110.0f + i * 54;
        bool hover = inside(mouseX, mouseY, 0, y, 200, 48);
        if (hover)
            handCursor = true;
        if (screen == i)
        {
            drawRect(0, y, 200, 48, COL_SIDE_HOVER, COL_SIDE_HOVER, 0);
            drawRect(0, y, 6, 48, COL_AMBER, COL_AMBER, 0);
        }
        else if (hover)
            drawRect(0, y, 200, 48, COL_SIDE_HOVER, COL_SIDE_HOVER, 0);

        char label[30];
        label[0] = '\0';
        appendNumber(label, i + 1, 30);
        appendText(label, "   ", 30);
        appendText(label, names[i], 30);
        drawText(label, 24, y + 12, 18, screen == i ? COL_WHITE : sf::Color(205, 198, 188), screen == i);

        if (clicked && inside(clickX, clickY, 0, y, 200, 48))
        {
            screen = i;
            focus = NULL;
            clicked = false;
        }
    }

    int freeDocs = 0;
    for (int i = 0; i < docCount; i++)
        if (docs[i].available == 1)
            freeDocs++;

    drawRect(20, 548, 160, 1, sf::Color(90, 82, 76), sf::Color(90, 82, 76), 0);
    char line[60];
    const char* labels[4] = { "Waiting", "On board", "Doctors free", "Records" };
    int values[4] = { waitingQueue.size(), triageBoard.size(), freeDocs, records.size() };
    for (int i = 0; i < 4; i++)
    {
        drawText(labels[i], 20, 566.0f + i * 30, 15, sf::Color(170, 162, 152), false);
        line[0] = '\0';
        appendNumber(line, values[i], 60);
        drawTextRight(line, 180, 564.0f + i * 30, 17, COL_WHITE, true);
    }
}

void GUI::drawStatusBar()
{
    drawRect(200, 716, 1000, 44, COL_SIDEBAR, COL_SIDEBAR, 0);
    sf::Color dot = statusError ? COL_RED : COL_GREEN;
    float age = statusClock.getElapsedTime().asSeconds();
    if (age < 1.0f)     // fading highlight on every new message
        drawRect(200, 716, 1000, 44, sf::Color(dot.r, dot.g, dot.b, (std::uint8_t)(150 * (1.0f - age))), dot, 0);
    drawRect(220, 732, 12, 12, dot, dot, 0);
    drawText(statusMsg, 244, 728, 16, sf::Color(235, 229, 219), false);
}

// ---------- Screen 1: Check-in ----------
void GUI::drawCheckIn()
{
    drawHeader("Patient Check-in", "Register a new patient. They join the waiting line in arrival order.");

    panel(220, 80, 360, 250, "New patient");
    drawText("Full name", 236, 126, 14, COL_MUTED, false);
    textBox(nameBox, 236, 146, 328, 36);
    drawText("Age", 236, 196, 14, COL_MUTED, false);
    textBox(ageBox, 236, 216, 120, 36);
    bool go = button("Check in patient", 236, 270, 328, 44, COL_RED, COL_WHITE, true, false);
    if (go || enterPressed)
    {
        enterPressed = false;
        doCheckIn();
    }

    panel(220, 350, 360, 170, "Totals");
    const char* labels[4] = { "Waiting for triage", "On ranked board", "Dispatched", "Patients on record" };
    int values[4] = { waitingQueue.size(), triageBoard.size(), records.countByStatus(DISPATCHED), records.size() };
    char num[20];
    for (int i = 0; i < 4; i++)
    {
        drawText(labels[i], 236, 396.0f + i * 28, 16, COL_TEXT, false);
        num[0] = '\0';
        appendNumber(num, values[i], 20);
        drawTextRight(num, 564, 394.0f + i * 28, 18, COL_TEXT, true);
    }

    panel(220, 540, 360, 160, "How it works");
    drawText("1. Check in the patient at the desk.", 236, 584, 15, COL_TEXT, false);
    drawText("2. Triage gives them a priority score.", 236, 610, 15, COL_TEXT, false);
    drawText("3. Dispatch sends the highest score", 236, 636, 15, COL_TEXT, false);
    drawText("    to a free doctor and shows the route.", 236, 656, 15, COL_TEXT, false);

    char title[80];
    title[0] = '\0';
    appendText(title, "Waiting line (", 80);
    appendNumber(title, waitingQueue.size(), 80);
    appendText(title, ")", 80);
    panel(600, 80, 580, 620, title);
    drawText("#", 620, 122, 13, COL_MUTED, true);
    drawText("ID", 670, 122, 13, COL_MUTED, true);
    drawText("NAME", 750, 122, 13, COL_MUTED, true);
    drawText("AGE", 1110, 122, 13, COL_MUTED, true);

    if (waitCount == 0)
        drawText("Nobody is waiting.", 620, 160, 17, COL_MUTED, false);

    char buf[20];
    for (int i = 0; i < waitCount && i < 17; i++)
    {
        float y = 144.0f + i * 31;
        if (i % 2 == 0)
            drawRect(601, y, 578, 31, COL_ROW, COL_ROW, 0);
        if (inside(mouseX, mouseY, 601, y, 578, 30))
        {
            drawRect(601, y, 578, 31, COL_TOPROW, COL_TOPROW, 0);
            handCursor = true;
            if (clicked && inside(clickX, clickY, 601, y, 578, 30))
            {
                clicked = false;
                openPatient(waitList[i].id);
            }
        }
        buf[0] = '\0';
        appendNumber(buf, i + 1, 20);
        drawText(buf, 620, y + 6, 16, COL_MUTED, false);
        buf[0] = '\0';
        appendNumber(buf, waitList[i].id, 20);
        drawText(buf, 670, y + 6, 16, COL_TEXT, true);
        drawText(waitList[i].name, 750, y + 6, 16, COL_TEXT, false);
        buf[0] = '\0';
        appendNumber(buf, waitList[i].age, 20);
        drawText(buf, 1110, y + 6, 16, COL_TEXT, false);
    }
    if (waitingQueue.size() > 17)
    {
        buf[0] = '\0';
        appendText(buf, "+ ", 20);
        appendNumber(buf, waitingQueue.size() - 17, 20);
        appendText(buf, " more", 20);
        drawText(buf, 620, 676, 14, COL_MUTED, false);
    }
}

// ---------- Screen 2: Triage ----------
void GUI::drawTriage()
{
    drawHeader("Triage and Dispatch", "Score the next patient, then dispatch the most critical one to a doctor.");

    // --- left: triage form ---
    panel(220, 80, 360, 440, "Triage next patient");
    Patient next;
    bool haveNext = waitingQueue.peek(next);
    if (haveNext)
    {
        drawText(next.name, 236, 122, 20, COL_TEXT, true);
        char info[80];
        info[0] = '\0';
        appendText(info, "ID ", 80);
        appendNumber(info, next.id, 80);
        appendText(info, "     Age ", 80);
        appendNumber(info, next.age, 80);
        appendText(info, "     ", 80);
        appendNumber(info, waitingQueue.size(), 80);
        appendText(info, " in line", 80);
        drawText(info, 236, 150, 14, COL_MUTED, false);
    }
    else
        drawText("No patients waiting. Check someone in first.", 236, 130, 15, COL_MUTED, false);

    drawText("Severity  (1 = minor, 5 = critical)", 236, 182, 14, COL_MUTED, false);
    int hrNow = textToInt(hrBox.text);
    int o2Now = textToInt(spo2Box.text);
    if (haveNext && selSeverity > 0 && hrNow >= 20 && hrNow <= 250 && o2Now >= 50 && o2Now <= 100)
    {
        char preview[30];
        preview[0] = '\0';
        appendText(preview, "Score: ", 30);
        appendNumber(preview, computeScore(selSeverity, next.age, hrNow, o2Now), 30);
        drawTextRight(preview, 564, 180, 16, COL_RED, true);
    }

    char num[4];
    for (int i = 1; i <= 5; i++)
    {
        num[0] = (char)('0' + i);
        num[1] = '\0';
        sf::Color base = (selSeverity == i) ? severityColor(i) : COL_LIGHT;
        sf::Color tc = (selSeverity == i) ? COL_WHITE : COL_TEXT;
        if (button(num, 236.0f + (i - 1) * 68, 202, 60, 40, base, tc, haveNext, selSeverity == i))
            selSeverity = i;
    }

    drawText("Heart rate (bpm)", 236, 258, 14, COL_MUTED, false);
    textBox(hrBox, 236, 278, 150, 34);
    drawText("Oxygen SpO2 (%)", 410, 258, 14, COL_MUTED, false);
    textBox(spo2Box, 410, 278, 150, 34);

    drawText("Specialization needed", 236, 326, 14, COL_MUTED, false);
    for (int i = 1; i <= 6; i++)
    {
        int col = (i - 1) % 2;
        int row = (i - 1) / 2;
        sf::Color base = (selSpec == i) ? COL_AMBER : COL_LIGHT;
        if (button(specName(i), 236.0f + col * 168, 346.0f + row * 38, 160, 34, base, COL_TEXT, haveNext, selSpec == i))
            selSpec = i;
    }

    bool add = button("Add to ranked board", 236, 468, 328, 42, COL_RED, COL_WHITE, haveNext, false);
    if (add || (enterPressed && haveNext))
    {
        enterPressed = false;
        doTriage();
    }

    // --- left bottom: last dispatch ---
    panel(220, 530, 360, 180, "Last dispatch");
    if (!haveDispatch)
        drawText("Nothing dispatched yet.", 236, 576, 15, COL_MUTED, false);
    else
    {
        char line[200];
        line[0] = '\0';
        appendText(line, dName, 200);
        appendText(line, "  (ID ", 200);
        appendNumber(line, dId, 200);
        appendText(line, ")", 200);
        drawText(line, 236, 568, 16, COL_TEXT, true);

        line[0] = '\0';
        appendText(line, docName, 200);
        appendText(line, " - ", 200);
        appendText(line, specName(docSpec), 200);
        drawText(line, 236, 592, 15, COL_TEXT, false);
        if (!docExact)
            drawText("Nearest specialist (exact one was busy)", 236, 612, 13, COL_AMBER, true);

        char l1[100], l2[100];
        l1[0] = l2[0] = '\0';
        for (int i = 0; i < pathCount; i++)
        {
            char* target = (i < 2) ? l1 : l2;
            if (target[0] != '\0')
                appendText(target, " > ", 100);
            appendText(target, hospital.nameOf(pathIds[i]), 100);
        }
        if (l2[0] != '\0')
            appendText(l1, " >", 100);
        drawText(l1, 236, 636, 14, COL_MUTED, false);
        drawText(l2, 236, 654, 14, COL_MUTED, false);

        char dist[40];
        dist[0] = '\0';
        appendText(dist, "Distance: ", 40);
        appendNumber(dist, pathDist, 40);
        appendText(dist, " m", 40);
        drawText(dist, 236, 680, 16, COL_RED, true);
        if (button("Show map", 460, 676, 104, 28, COL_LIGHT, COL_TEXT, true, false))
            screen = 3;
    }

    // --- right: ranked board ---
    panel(600, 80, 580, 340, "Ranked board - most critical first");
    drawText("#", 616, 118, 13, COL_MUTED, true);
    drawText("ID", 650, 118, 13, COL_MUTED, true);
    drawText("NAME", 710, 118, 13, COL_MUTED, true);
    drawText("SCORE", 880, 118, 13, COL_MUTED, true);
    drawText("NEEDS", 1030, 118, 13, COL_MUTED, true);

    if (rankedCount == 0)
        drawText("Board is empty. Triage a patient to add them here.", 616, 150, 16, COL_MUTED, false);

    char buf[20];
    for (int i = 0; i < rankedCount && i < 10; i++)
    {
        float y = 138.0f + i * 27;
        if (i == 0)
            drawRect(601, y, 578, 27, COL_TOPROW, COL_TOPROW, 0);
        else if (i % 2 == 0)
            drawRect(601, y, 578, 27, COL_ROW, COL_ROW, 0);
        if (inside(mouseX, mouseY, 601, y, 578, 26))
        {
            drawRect(601, y, 578, 27, COL_STRIP, COL_STRIP, 0);
            handCursor = true;
            if (clicked && inside(clickX, clickY, 601, y, 578, 26))
            {
                clicked = false;
                openPatient(ranked[i].id);
            }
        }

        buf[0] = '\0';
        appendNumber(buf, i + 1, 20);
        drawText(buf, 616, y + 4, 15, COL_MUTED, false);
        buf[0] = '\0';
        appendNumber(buf, ranked[i].id, 20);
        drawText(buf, 650, y + 4, 15, COL_TEXT, true);
        drawText(ranked[i].name, 710, y + 4, 15, COL_TEXT, false);

        buf[0] = '\0';
        appendNumber(buf, ranked[i].score, 20);
        drawText(buf, 880, y + 4, 15, COL_TEXT, true);
        float barW = ranked[i].score * 80.0f / 135.0f;
        drawRect(920, y + 9, 80, 9, COL_STRIP, COL_STRIP, 0);
        drawRect(920, y + 9, barW, 9, severityColor(ranked[i].severity), COL_STRIP, 0);
        drawText(specName(ranked[i].spec), 1030, y + 4, 14, COL_TEXT, false);
    }

    if (button("Dispatch most critical patient", 600, 430, 580, 44, COL_RED, COL_WHITE, rankedCount > 0, false))
        doDispatch();

    // --- right bottom: doctors ---
    panel(600, 484, 580, 226, "Doctors   (click a busy doctor to make available)");
    for (int i = 0; i < docCount; i++)
    {
        float y = 524.0f + i * 26;
        if (i % 2 == 0)
            drawRect(601, y, 578, 26, COL_ROW, COL_ROW, 0);
        bool free = (docs[i].available == 1);
        if (!free && inside(mouseX, mouseY, 601, y, 578, 26))
        {
            drawRect(601, y, 578, 26, COL_TOPROW, COL_TOPROW, 0);
            handCursor = true;
        }
        drawRect(620, y + 7, 12, 12, free ? COL_GREEN : COL_RED, free ? COL_GREEN : COL_RED, 0);
        drawText(docs[i].name, 646, y + 4, 15, COL_TEXT, true);
        drawText(specName(docs[i].spec), 800, y + 4, 15, COL_TEXT, false);
        drawTextRight(free ? "Available" : "Busy", 1164, y + 4, 15, free ? COL_GREEN : COL_RED, true);

        if (!free && clicked && inside(clickX, clickY, 601, y, 578, 26))
        {
            Doctor* d = doctors.findById(docs[i].id);
            if (d != NULL)
            {
                d->available = 1;
                char msg[100];
                msg[0] = '\0';
                appendText(msg, d->name, 100);
                appendText(msg, " is now available.", 100);
                setStatus(msg, false);
                ofstream log("history.log", ios::app);
                log << "DOCTOR_FREE  id=" << d->id << " name=" << d->name << endl;
                log.close();
                saveEverything();
            }
            clicked = false;
        }
    }
}

// ---------- Screen 3: Search ----------
void GUI::drawSearch()
{
    drawHeader("Find a Patient", "Look up any patient by ID using the hash table.");

    panel(220, 80, 960, 110, "Search by patient ID");
    drawText("Patient ID", 236, 122, 14, COL_MUTED, false);
    textBox(searchBox, 236, 142, 200, 36);
    bool go = button("Search", 452, 142, 140, 36, COL_RED, COL_WHITE, true, false);
    if (go || enterPressed)
    {
        enterPressed = false;
        doSearch();
    }

    panel(220, 210, 960, 300, "Patient record");
    if (!searched)
    {
        drawText("Type an ID and press Search.", 240, 260, 17, COL_MUTED, false);
        return;
    }
    if (!searchFound)
    {
        char msg[80];
        msg[0] = '\0';
        appendText(msg, "No patient with ID ", 80);
        appendNumber(msg, searchedId, 80);
        appendText(msg, " was found.", 80);
        drawText(msg, 240, 260, 18, COL_RED, true);
        return;
    }

    Patient& p = searchResult;
    drawText(p.name, 240, 252, 28, COL_TEXT, true);

    const char* statusText = "Waiting for triage";
    sf::Color statusColor = COL_AMBER;
    if (p.status == TRIAGED) { statusText = "On ranked board"; statusColor = COL_RED; }
    if (p.status == DISPATCHED) { statusText = "Dispatched"; statusColor = COL_GREEN; }
    drawRect(240, 296, 200, 30, statusColor, statusColor, 0);
    drawTextCentered(statusText, 240, 296, 200, 30, 16, COL_WHITE, true);

    const char* labels[6] = { "Patient ID", "Age", "Needs", "Severity", "Priority score", "Vitals" };
    char vals[6][60];
    for (int i = 0; i < 6; i++)
        vals[i][0] = '\0';
    appendNumber(vals[0], p.id, 60);
    appendNumber(vals[1], p.age, 60);
    bool scored = (p.status != WAITING);
    if (scored)
    {
        appendText(vals[2], specName(p.spec), 60);
        appendNumber(vals[3], p.severity, 60);
        appendText(vals[3], " of 5", 60);
        appendNumber(vals[4], p.score, 60);
        appendNumber(vals[5], p.heartRate, 60);
        appendText(vals[5], " bpm,  SpO2 ", 60);
        appendNumber(vals[5], p.spo2, 60);
        appendText(vals[5], "%", 60);
    }
    else
    {
        for (int i = 2; i < 6; i++)
            appendText(vals[i], "not triaged yet", 60);
    }
    for (int i = 0; i < 6; i++)
    {
        float x = 240.0f + (i % 3) * 300;
        float y = 360.0f + (i / 3) * 70;
        drawText(labels[i], x, y, 14, COL_MUTED, false);
        drawText(vals[i], x, y + 22, 19, COL_TEXT, true);
    }
}

// ---------- Screen 4: Route ----------
void GUI::drawRoute()
{
    drawHeader("Hospital Route", "Shortest corridor route from the Emergency Entrance (Dijkstra on the graph).");
    panel(220, 80, 960, 620, "Hospital map");

    drawText("Route to:", 236, 128, 15, COL_MUTED, true);
    for (int i = 1; i <= 6; i++)
    {
        bool sel = (pathCount > 0 && pathIds[pathCount - 1] == i);
        if (button(specName(i), 316.0f + (i - 1) * 142, 120, 136, 34, sel ? COL_AMBER : COL_LIGHT, COL_TEXT, true, sel))
            showRouteTo(i);
    }

    // corridors
    for (GVertex* v = hospital.getHead(); v != NULL; v = v->next)
    {
        if (v->id < 0 || v->id > 6)
            continue;
        for (GEdge* e = v->edges; e != NULL; e = e->next)
        {
            if (v->id >= e->to || e->to > 6)
                continue;
            bool onPath = false;
            for (int i = 0; i + 1 < pathCount; i++)
                if ((pathIds[i] == v->id && pathIds[i + 1] == e->to) ||
                    (pathIds[i] == e->to && pathIds[i + 1] == v->id))
                    onPath = true;

            float x1 = NODE_X[v->id], y1 = NODE_Y[v->id];
            float x2 = NODE_X[e->to], y2 = NODE_Y[e->to];
            if (onPath)
                drawLine(x1, y1, x2, y2, 7, COL_RED);
            else
                drawLine(x1, y1, x2, y2, 3, sf::Color(196, 187, 173));

            // distance label in the middle of the corridor
            float mx = (x1 + x2) / 2;
            float my = (y1 + y2) / 2;
            char d[10];
            d[0] = '\0';
            appendNumber(d, e->weight, 10);
            appendText(d, " m", 10);
            drawRect(mx - 22, my - 11, 44, 22, COL_PANEL, onPath ? COL_RED : COL_BORDER, 1);
            drawTextCentered(d, mx - 22, my - 11, 44, 22, 13, onPath ? COL_RED : COL_MUTED, true);
        }
    }

    // departments
    for (GVertex* v = hospital.getHead(); v != NULL; v = v->next)
    {
        if (v->id < 0 || v->id > 6)
            continue;
        bool onPath = false;
        for (int i = 0; i < pathCount; i++)
            if (pathIds[i] == v->id)
                onPath = true;
        bool isDest = (pathCount > 0 && pathIds[pathCount - 1] == v->id);

        sf::Color fill = COL_WHITE;
        sf::Color textCol = COL_TEXT;
        if (v->id == 0) { fill = COL_SIDEBAR; textCol = COL_WHITE; }
        else if (isDest) { fill = COL_AMBER; }
        else if (onPath) { fill = COL_RED; textCol = COL_WHITE; }

        float x = NODE_X[v->id] - 75;
        float y = NODE_Y[v->id] - 22;
        drawRect(x, y, 150, 44, fill, onPath || v->id == 0 ? COL_TEXT : COL_BORDER, 2);
        drawTextCentered(v->name, x, y, 150, 44, 15, textCol, true);

        if (v->id != 0 && inside(mouseX, mouseY, x, y, 150, 44))
        {
            drawRect(x - 3, y - 3, 156, 50, sf::Color::Transparent, COL_AMBER, 3);
            handCursor = true;
            if (clicked && inside(clickX, clickY, x, y, 150, 44))
            {
                clicked = false;
                showRouteTo(v->id);
            }
        }
    }

    // marker that keeps driving along the chosen route
    float total = 0;
    for (int i = 0; i + 1 < pathCount; i++)
        total += hypot(NODE_X[pathIds[i + 1]] - NODE_X[pathIds[i]], NODE_Y[pathIds[i + 1]] - NODE_Y[pathIds[i]]);
    if (total > 0)
    {
        float left = fmod(clock.getElapsedTime().asSeconds() * 220.0f, total);
        for (int i = 0; i + 1 < pathCount; i++)
        {
            float x1 = NODE_X[pathIds[i]], y1 = NODE_Y[pathIds[i]];
            float dx = NODE_X[pathIds[i + 1]] - x1, dy = NODE_Y[pathIds[i + 1]] - y1;
            float len = hypot(dx, dy);
            if (left <= len)
            {
                float cx = x1 + dx * left / len, cy = y1 + dy * left / len;
                drawRect(cx - 12, cy - 12, 24, 24, COL_WHITE, COL_RED, 2);
                drawRect(cx - 7, cy - 2, 14, 4, COL_RED, COL_RED, 0);
                drawRect(cx - 2, cy - 7, 4, 14, COL_RED, COL_RED, 0);
                break;
            }
            left -= len;
        }
    }

    // legend
    drawLine(236, 640, 276, 640, 7, COL_RED);
    drawText("shortest route", 286, 631, 14, COL_MUTED, false);
    drawLine(420, 640, 460, 640, 3, sf::Color(196, 187, 173));
    drawText("corridor (distance in meters)", 470, 631, 14, COL_MUTED, false);

    // route summary
    if (pathCount == 0)
        drawText("Pick a department above to see the shortest route.", 236, 664, 17, COL_MUTED, false);
    else
    {
        char line[200];
        line[0] = '\0';
        appendText(line, "Route: ", 200);
        for (int i = 0; i < pathCount; i++)
        {
            if (i > 0)
                appendText(line, "  >  ", 200);
            appendText(line, hospital.nameOf(pathIds[i]), 200);
        }
        drawText(line, 236, 664, 17, COL_TEXT, true);
        char dist[30];
        dist[0] = '\0';
        appendNumber(dist, pathDist, 30);
        appendText(dist, " m", 30);
        drawTextRight(dist, 1164, 662, 22, COL_RED, true);
    }
}

// ---------- actions ----------
void GUI::refreshLists()
{
    waitCount = waitingQueue.fill(waitList, 30);
    rankedCount = triageBoard.fillRanked(ranked, 10);
    docCount = doctors.fillAll(docs, 20);
}

void GUI::saveEverything()
{
    savePatients(waitingQueue, records);
    saveDoctors(doctors);
    saveGraph(hospital);
}

void GUI::doCheckIn()
{
    if (nameBox.len == 0)
    {
        setStatus("Please enter the patient's name.", true);
        return;
    }
    int age = textToInt(ageBox.text);
    if (age < 0 || age > 120)
    {
        setStatus("Please enter a valid age (0 to 120).", true);
        return;
    }

    Patient p;
    p.id = nextId;
    nextId++;
    copyText(p.name, nameBox.text);
    p.age = age;
    p.severity = 0;
    p.heartRate = 0;
    p.spo2 = 0;
    p.spec = 0;
    p.score = 0;
    p.status = WAITING;

    waitingQueue.enqueue(p);
    records.insert(p);

    ofstream log("history.log", ios::app);
    log << "CHECK-IN  id=" << p.id << " name=" << p.name << " age=" << p.age << endl;
    log.close();

    char msg[120];
    msg[0] = '\0';
    appendText(msg, "Checked in ", 120);
    appendText(msg, p.name, 120);
    appendText(msg, " - patient ID ", 120);
    appendNumber(msg, p.id, 120);
    setStatus(msg, false);

    clearBox(nameBox);
    clearBox(ageBox);
    focus = &nameBox;
    saveEverything();
}

void GUI::doTriage()
{
    int hr = textToInt(hrBox.text);
    int spo2 = textToInt(spo2Box.text);
    if (selSeverity == 0)
    {
        setStatus("Choose a severity from 1 to 5.", true);
        return;
    }
    if (hr < 20 || hr > 250)
    {
        setStatus("Heart rate must be between 20 and 250.", true);
        return;
    }
    if (spo2 < 50 || spo2 > 100)
    {
        setStatus("SpO2 must be between 50 and 100.", true);
        return;
    }
    if (selSpec == 0)
    {
        setStatus("Choose the specialization needed.", true);
        return;
    }

    Patient p;
    if (!waitingQueue.dequeue(p))
    {
        setStatus("No patients are waiting.", true);
        return;
    }
    p.severity = selSeverity;
    p.heartRate = hr;
    p.spo2 = spo2;
    p.spec = selSpec;
    p.score = computeScore(p.severity, p.age, p.heartRate, p.spo2);
    p.status = TRIAGED;

    triageBoard.insert(p);
    records.insert(p);

    ofstream log("history.log", ios::app);
    log << "TRIAGE    id=" << p.id << " score=" << p.score << " severity=" << p.severity
        << " needs=" << specName(p.spec) << endl;
    log.close();

    char msg[120];
    msg[0] = '\0';
    appendText(msg, p.name, 120);
    appendText(msg, " scored ", 120);
    appendNumber(msg, p.score, 120);
    appendText(msg, " and was added to the ranked board.", 120);
    setStatus(msg, false);

    selSeverity = 0;
    selSpec = 0;
    clearBox(hrBox);
    clearBox(spo2Box);
    focus = NULL;
    saveEverything();
}

void GUI::doDispatch()
{
    Patient p;
    if (!triageBoard.peekMax(p))
    {
        setStatus("Nobody is on the ranked board.", true);
        return;
    }
    Doctor* d = doctors.findAvailable(p.spec);
    if (d == NULL)
    {
        setStatus("No doctor is free. Click a busy doctor to make them available.", true);
        return;
    }

    triageBoard.removeMax(p);
    d->available = 0;
    p.status = DISPATCHED;
    records.insert(p);

    haveDispatch = true;
    copyText(dName, p.name);
    dId = p.id;
    dScore = p.score;
    copyText(docName, d->name);
    docSpec = d->spec;
    docExact = (d->spec == p.spec);
    pathDist = hospital.pathIds(0, d->spec, pathIds, 10, pathCount);

    ofstream log("history.log", ios::app);
    log << "DISPATCH  id=" << p.id << " name=" << p.name << " doctor=" << d->name << " route=";
    hospital.shortestPath(0, d->spec, log);
    log << " distance=" << pathDist << endl;
    log.close();

    char msg[160];
    msg[0] = '\0';
    appendText(msg, "Dispatched ", 160);
    appendText(msg, p.name, 160);
    appendText(msg, " to ", 160);
    appendText(msg, d->name, 160);
    appendText(msg, " (", 160);
    appendText(msg, specName(d->spec), 160);
    appendText(msg, ").", 160);
    setStatus(msg, false);
    saveEverything();
}

void GUI::doSearch()
{
    int id = textToInt(searchBox.text);
    if (id <= 0)
    {
        setStatus("Enter a patient ID (numbers only).", true);
        return;
    }
    searched = true;
    searchedId = id;
    Patient* p = records.find(id);
    if (p == NULL)
    {
        searchFound = false;
        setStatus("No patient with that ID.", true);
    }
    else
    {
        searchFound = true;
        searchResult = *p;
        setStatus("Patient found.", false);
    }
}

void GUI::showRouteTo(int dept)
{
    pathDist = hospital.pathIds(0, dept, pathIds, 10, pathCount);
    char msg[120];
    msg[0] = '\0';
    appendText(msg, "Route to ", 120);
    appendText(msg, hospital.nameOf(dept), 120);
    appendText(msg, ": ", 120);
    appendNumber(msg, pathDist, 120);
    appendText(msg, " m", 120);
    setStatus(msg, false);
}

// ---------- main loop ----------
void GUI::run()
{
    while (window.isOpen())
    {
        while (const std::optional<sf::Event> event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }
            else if (const auto* press = event->getIf<sf::Event::MouseButtonPressed>())
            {
                if (press->button == sf::Mouse::Button::Left)
                {
                    clicked = true;
                    clickX = (float)press->position.x;
                    clickY = (float)press->position.y;
                    focus = NULL;
                }
            }
            else if (const auto* text = event->getIf<sf::Event::TextEntered>())
            {
                typeChar(text->unicode);
            }
            else if (const auto* key = event->getIf<sf::Event::KeyPressed>())
            {
                if (key->code == sf::Keyboard::Key::Enter)
                    enterPressed = true;
                else if (key->code == sf::Keyboard::Key::Tab)
                {
                    if (screen == 0)
                        focus = (focus == &nameBox) ? &ageBox : &nameBox;
                    else if (screen == 1)
                        focus = (focus == &hrBox) ? &spo2Box : &hrBox;
                    else if (screen == 2)
                        focus = &searchBox;
                }
                else if (key->code == sf::Keyboard::Key::Escape)
                    focus = NULL;
                else
                {
                    const sf::Keyboard::Key tabs[4] = { sf::Keyboard::Key::F1, sf::Keyboard::Key::F2,
                                                        sf::Keyboard::Key::F3, sf::Keyboard::Key::F4 };
                    for (int i = 0; i < 4; i++)
                        if (key->code == tabs[i])
                        {
                            screen = i;
                            focus = NULL;
                        }
                }
            }
        }

        sf::Vector2i mp = sf::Mouse::getPosition(window);
        mouseX = (float)mp.x;
        mouseY = (float)mp.y;

        refreshLists();
        handCursor = false;
        window.clear(COL_BG);
        drawSidebar();
        if (screen == 0) drawCheckIn();
        else if (screen == 1) drawTriage();
        else if (screen == 2) drawSearch();
        else drawRoute();
        drawStatusBar();
        window.display();

        static const sf::Cursor arrow = sf::Cursor::createFromSystem(sf::Cursor::Type::Arrow).value();
        static const sf::Cursor hand = sf::Cursor::createFromSystem(sf::Cursor::Type::Hand).value();
        window.setMouseCursor(handCursor ? hand : arrow);

        clicked = false;
        enterPressed = false;
    }
}
