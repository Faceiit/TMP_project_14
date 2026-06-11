#include "clienthandler.h"
#include "database.h"
#include <QDebug>
#include "md5.h"
#include "secantmethod.h"

int ClientHandler::s_nextId = 0;

ClientHandler::ClientHandler(QTcpSocket* socket, QObject *parent)
    : QObject(parent), m_authenticated(false), m_socket(socket), m_clientId(s_nextId++)
{
    m_socket->setParent(this);
    connect(m_socket, &QTcpSocket::readyRead, this, &ClientHandler::onReadyRead);
    connect(m_socket, &QTcpSocket::disconnected, this, &ClientHandler::onDisconnected);
    qDebug().noquote() << QString("[Client %1] Connected").arg(m_clientId);
    m_socket->write("Connected to server!\r\n");
}

ClientHandler::~ClientHandler() { m_socket->close(); }

void ClientHandler::onReadyRead()
{
    m_buffer.append(m_socket->readAll());
    int newlinePos;
    while ((newlinePos = m_buffer.indexOf('\n')) != -1) {
        QByteArray line = m_buffer.left(newlinePos + 1);
        m_buffer.remove(0, newlinePos + 1);
        line.chop(1);
        if (line.endsWith('\r')) line.chop(1);
        processCommand(QString::fromUtf8(line).trimmed());
    }
}

void ClientHandler::processCommand(const QString &cmd)
{
    if (cmd.isEmpty()) return;

    qDebug().noquote() << QString("[Client %1] Sent: %2").arg(m_clientId).arg(cmd);

    QStringList parts = cmd.split(' ', Qt::SkipEmptyParts);
    if (parts.isEmpty()) return;

    QString command = parts[0].toUpper();

    // Команды без авторизации
    if (command == "HELP") {
        helpMenu();
    } else if (command == "QUIT") {
        handleQuit();
    } else if (command == "REGISTER") {
        handleRegister(parts);
    } else if (command == "LOGIN") {
        handleLogin(parts);
    }
    // Команды, требующие авторизации
    else if (m_authenticated) {
        if (command == "LOGOUT") {
            handleLogout();
        } else if (command == "DES") {
            handleDes(parts);
        } else if (command == "MD5") {
            handleMd5(parts);
        } else if (command == "SECANT") {
            handleSecant(parts);
        } else if (command == "GRAPH_CYCLE") {
            handleGraphCycle(parts);
        } else {
            sendResponse("Unknown command.");
        }
    } else {
        sendResponse("Unknown command.");
    }
}

void ClientHandler::helpMenu()
{
    sendResponse("Available commands:\r\n"
                 "HELP - show this help message\r\n"
                 "REGISTER <login> <pass> - register a new user\r\n"
                 "LOGIN <login> <pass> - authenticate user\r\n"
                 "QUIT - disconnect\r\n"
                 "\r\n"
                 "After authentication:\r\n"
                 "DES <text> <key> - encrypt text via DES\r\n"
                 "MD5 <text> - get MD5 hash\r\n"
                 "SECANT <args> - solve equation\r\n"
                 "GRAPH_CYCLE <args> - verify graph cycle\r\n"
                 "LOGOUT - log out\r\n");
}

void ClientHandler::handleQuit()
{
    sendResponse("Goodbye!");
    m_socket->disconnectFromHost();
}

void ClientHandler::handleRegister(const QStringList &parts)
{
    if (parts.size() != 3) {
        sendResponse("Usage: REGISTER login password");
        return;
    }
    if (Database::getInstance()->addUser(parts[1], parts[2])) {
        sendResponse("Registration successful.");
    } else {
        sendResponse("Registration failed (user may already exist).");
    }
}

void ClientHandler::handleLogin(const QStringList &parts)
{
    if (parts.size() != 3) {
        sendResponse("Usage: LOGIN login password");
        return;
    }
    if (Database::getInstance()->checkUser(parts[1], parts[2])) {
        m_authenticated = true;
        sendResponse("Authentication successful. Welcome!");
    } else {
        sendResponse("Authentication failed. Invalid login or password.");
    }
}

void ClientHandler::handleLogout()
{
    m_authenticated = false;
    sendResponse("You have been logged out.");
}

void ClientHandler::handleDes(const QStringList &parts)
{
    sendResponse("DES result: not implemented yet.");
}

void ClientHandler::handleMd5(const QStringList &parts) {
    if (parts.size() < 2) {
        sendResponse("Usage: MD5 <text>");
        return;
    }

    QString text = parts.mid(1).join(" ");
    QString result = MD5::hash(text);

    sendResponse("MD5 Hash: " + result);
}

void ClientHandler::handleSecant(const QStringList &parts) {
    // Формат: SECANT <expression> <x0> <x1> <epsilon>
    if (parts.size() != 5) {
        sendResponse("Usage: SECANT <function> <x0> <x1> <epsilon>");
        sendResponse("Example: SECANT x^2-4 1 3 0.001");
        return;
    }

    QString expression = parts[1];
    bool x0Ok, x1Ok, epsOk;
    double x0 = parts[2].toDouble(&x0Ok);
    double x1 = parts[3].toDouble(&x1Ok);
    double epsilon = parts[4].toDouble(&epsOk);

    if (!x0Ok || !x1Ok || !epsOk) {
        sendResponse("Invalid numeric values. Please enter valid numbers for x0, x1, and epsilon.");
        return;
    }

    SecantMethod solver;
    SecantMethod::Result result = solver.findRoot(expression, x0, x1, epsilon);

    if (result.success) {
        sendResponse(QString("Root found at x = %1 (iterations: %2)")
                         .arg(result.root, 0, 'g', 12)
                         .arg(result.iterations));
        double fValue = solver.evaluateFunction(expression, result.root);
        if (!std::isnan(fValue)) {
            sendResponse(QString("f(x) = %1").arg(fValue, 0, 'g', 12));
        }
    } else {
        sendResponse(QString("Secant method error: %1").arg(result.errorMsg));
    }
}

void ClientHandler::handleGraphCycle(const QStringList &parts)
{
    sendResponse("GRAPH_CYCLE result: not implemented yet.");
}

void ClientHandler::sendResponse(const QString &msg)
{
    m_socket->write(msg.toUtf8() + "\r\n");
}

void ClientHandler::onDisconnected()
{
    qDebug().noquote() << QString("[Client %1] Disconnected").arg(m_clientId);
    emit disconnected(this);
    deleteLater();
}
