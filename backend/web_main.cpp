 
#include "crow.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include "functions.h"
#include <cstdlib>

using namespace std;

// Function to read a file
string readFile(string fileName)
{
    ifstream file(fileName);
    stringstream content;

    if (file.is_open())
    {
        content << file.rdbuf();
        file.close();
    }

    return content.str();
}

int main()
{
    crow::SimpleApp app;

    // Password Strength Checker API
    CROW_ROUTE(app, "/api/strength").methods(crow::HTTPMethod::Post)
    ([](const crow::request& req)
    {
        auto data = crow::json::load(req.body);

        if (!data || !data.has("password"))
            return crow::response(400, "Invalid password data!");

        string password = data["password"].s();

        crow::json::wvalue result;
        result["result"] = passwordStrengthResult(password);

        return crow::response(result);
    });

    // Password Score and Tips API
    CROW_ROUTE(app, "/api/score").methods(crow::HTTPMethod::Post)
    ([](const crow::request& req)
    {
        auto data = crow::json::load(req.body);

        if (!data || !data.has("password"))
            return crow::response(400, "Invalid password data!");

        string password = data["password"].s();

        crow::json::wvalue result;
        result["result"] = passwordScoreResult(password);

        return crow::response(result);
    });

    // Password Generator API
    CROW_ROUTE(app, "/api/generate").methods(crow::HTTPMethod::Post)
    ([](const crow::request& req)
    {
        auto data = crow::json::load(req.body);

        if (!data || !data.has("length"))
            return crow::response(400, "Invalid length data!");

        int length = data["length"].i();

        if (length < 8 || length > 30)
            return crow::response(400, "Length must be between 8 and 30!");

        crow::json::wvalue result;
        result["result"] = passwordGeneratorResult(length);

        return crow::response(result);
    });

    // Crack Time Estimate API
    CROW_ROUTE(app, "/api/cracktime").methods(crow::HTTPMethod::Post)
    ([](const crow::request& req)
    {
        auto data = crow::json::load(req.body);

        if (!data || !data.has("password"))
            return crow::response(400, "Invalid password data!");

        string password = data["password"].s();

        crow::json::wvalue result;
        result["result"] = crackTimeResult(password);

        return crow::response(result);
    });

    // Cipher Lab API
    CROW_ROUTE(app, "/api/cipher").methods(crow::HTTPMethod::Post)
    ([](const crow::request& req)
    {
        auto data = crow::json::load(req.body);

        if (!data || !data.has("message") ||
            !data.has("shift") || !data.has("choice"))
        {
            return crow::response(400, "Invalid cipher data!");
        }

        string message = data["message"].s();
        int shift = data["shift"].i();
        int choice = data["choice"].i();

        crow::json::wvalue result;
        result["result"] = cipherResult(message, shift, choice);

        return crow::response(result);
    });

    // Brute Force Demo API
    CROW_ROUTE(app, "/api/bruteforce").methods(crow::HTTPMethod::Post)
    ([](const crow::request& req)
    {
        auto data = crow::json::load(req.body);

        if (!data || !data.has("password"))
        {
            return crow::response(400, "Invalid password data!");
        }

        string password = data["password"].s();

        crow::json::wvalue result;
        result["result"] = bruteForceResult(password);

        return crow::response(result);
    });

    // Homepage
    CROW_ROUTE(app, "/")([]()
    {
        string html = readFile("../frontend/index.html");

        if (html.empty())
            return crow::response(404, "HTML file not found!");

        crow::response response(html);
        response.set_header("Content-Type", "text/html");
        return response;
    });

    // Strength Checker Page
    CROW_ROUTE(app, "/strength.html")([]()
    {
        string html = readFile("../frontend/strength.html");

        if (html.empty())
            return crow::response(404, "Strength page not found!");

        crow::response response(html);
        response.set_header("Content-Type", "text/html");
        return response;
    });

    // Score and Tips Page
    CROW_ROUTE(app, "/score.html")([]()
    {
        string html = readFile("../frontend/score.html");

        if (html.empty())
            return crow::response(404, "Score page not found!");

        crow::response response(html);
        response.set_header("Content-Type", "text/html");
        return response;
    });

    // Password Generator Page
    CROW_ROUTE(app, "/generator.html")([]()
    {
        string html = readFile("../frontend/generator.html");

        if (html.empty())
            return crow::response(404, "Generator page not found!");

        crow::response response(html);
        response.set_header("Content-Type", "text/html");
        return response;
    });

    // Crack Time Estimate Page
    CROW_ROUTE(app, "/cracktime.html")([]()
    {
        string html = readFile("../frontend/cracktime.html");

        if (html.empty())
            return crow::response(404, "Crack Time page not found!");

        crow::response response(html);
        response.set_header("Content-Type", "text/html");
        return response;
    });

    // Cipher Lab Page
    CROW_ROUTE(app, "/cipher.html")([]()
    {
        string html = readFile("../frontend/cipher.html");

        if (html.empty())
            return crow::response(404, "Cipher Lab page not found!");

        crow::response response(html);
        response.set_header("Content-Type", "text/html");
        return response;
    });

    // Brute Force Demo Page
    CROW_ROUTE(app, "/bruteforce.html")([]()
    {
        string html = readFile("../frontend/bruteforce.html");

        if (html.empty())
            return crow::response(404, "Brute Force page not found!");

        crow::response response(html);
        response.set_header("Content-Type", "text/html");
        return response;
    });

    // CSS file
    CROW_ROUTE(app, "/style.css")([]()
    {
        crow::response response(readFile("../frontend/style.css"));
        response.set_header("Content-Type", "text/css");
        return response;
    });

    // JavaScript file
    CROW_ROUTE(app, "/script.js")([]()
    {
        crow::response response(readFile("../frontend/script.js"));
        response.set_header("Content-Type", "application/javascript");
        return response;
    });

    cout << "CYBER SHIELD server is starting..." << endl;
    cout << "Open http://localhost:18080" << endl;

   const char* port = std::getenv("PORT");
int serverPort = port ? std::stoi(port) : 18080;

app.port(serverPort).multithreaded().run();
    return 0;
}
