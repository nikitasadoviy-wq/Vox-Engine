#include <vox/ide/Lsp/LspClient.hpp>

#include <QJsonDocument>
#include <QJsonParseError>
#include <QRegularExpression>

namespace vox::ide::lsp {
namespace {

constexpr qsizetype kMaximumHeaderBytes = 8 * 1024;
constexpr qsizetype kMaximumMessageBytes = 16 * 1024 * 1024;

} // namespace

LspClient::LspClient(QObject* parent)
    : QObject(parent) {
    connect(&m_process, &QProcess::readyReadStandardOutput,
            this, &LspClient::HandleStandardOutput);
    connect(&m_process, &QProcess::readyReadStandardError,
            this, &LspClient::HandleStandardError);
    connect(&m_process, &QProcess::errorOccurred,
            this, &LspClient::HandleProcessError);
    connect(&m_process,
            qOverload<int, QProcess::ExitStatus>(&QProcess::finished),
            this,
            [this](int exitCode, QProcess::ExitStatus) {
                m_receiveBuffer.clear();
                emit ServerStopped(exitCode);
            });
}

LspClient::~LspClient() {
    Stop();
}

bool LspClient::Start(const QString& program, const QStringList& arguments) {
    if (IsRunning() || program.trimmed().isEmpty()) {
        emit ErrorOccurred(QStringLiteral("Language server is already running or its executable path is empty."));
        return false;
    }

    m_receiveBuffer.clear();
    m_process.setProgram(program);
    m_process.setArguments(arguments);
    m_process.setProcessChannelMode(QProcess::SeparateChannels);
    m_process.start();

    if (!m_process.waitForStarted(1500)) {
        emit ErrorOccurred(QStringLiteral("Could not start language server '%1': %2")
                               .arg(program, m_process.errorString()));
        return false;
    }

    emit ServerStarted();
    return true;
}

void LspClient::Stop() {
    if (m_process.state() == QProcess::NotRunning) {
        return;
    }

    m_process.terminate();
    if (!m_process.waitForFinished(1500)) {
        m_process.kill();
        m_process.waitForFinished(1000);
    }
}

bool LspClient::IsRunning() const noexcept {
    return m_process.state() != QProcess::NotRunning;
}

qint64 LspClient::SendRequest(const QString& method, const QJsonObject& params) {
    if (!IsRunning()) {
        emit ErrorOccurred(QStringLiteral("Cannot send an LSP request: language server is not running."));
        return -1;
    }

    const qint64 requestId = m_nextRequestId++;
    QJsonObject message{
        {QStringLiteral("jsonrpc"), QStringLiteral("2.0")},
        {QStringLiteral("id"), static_cast<double>(requestId)},
        {QStringLiteral("method"), method},
        {QStringLiteral("params"), params}
    };
    SendMessage(message);
    return requestId;
}

void LspClient::SendNotification(const QString& method, const QJsonObject& params) {
    if (!IsRunning()) {
        emit ErrorOccurred(QStringLiteral("Cannot send an LSP notification: language server is not running."));
        return;
    }

    QJsonObject message{
        {QStringLiteral("jsonrpc"), QStringLiteral("2.0")},
        {QStringLiteral("method"), method},
        {QStringLiteral("params"), params}
    };
    SendMessage(message);
}

void LspClient::HandleStandardOutput() {
    m_receiveBuffer.append(m_process.readAllStandardOutput());
    ParseIncomingMessages();
}

void LspClient::HandleStandardError() {
    const QString output = QString::fromUtf8(m_process.readAllStandardError()).trimmed();
    if (!output.isEmpty()) {
        emit StandardErrorReceived(output);
    }
}

void LspClient::HandleProcessError(QProcess::ProcessError error) {
    if (error == QProcess::FailedToStart) {
        emit ErrorOccurred(QStringLiteral("Language server failed to start: %1").arg(m_process.errorString()));
        return;
    }

    if (error == QProcess::Crashed) {
        emit ErrorOccurred(QStringLiteral("Language server process crashed."));
    }
}

void LspClient::SendMessage(const QJsonObject& message) {
    const QByteArray payload = QJsonDocument(message).toJson(QJsonDocument::Compact);
    const QByteArray header = "Content-Length: " + QByteArray::number(payload.size()) + "\r\n\r\n";
    m_process.write(header);
    m_process.write(payload);
}

void LspClient::ParseIncomingMessages() {
    while (true) {
        const qsizetype headerEnd = m_receiveBuffer.indexOf("\r\n\r\n");
        if (headerEnd < 0) {
            if (m_receiveBuffer.size() > kMaximumHeaderBytes) {
                emit ErrorOccurred(QStringLiteral("LSP protocol error: header exceeded the size limit."));
                m_receiveBuffer.clear();
            }
            return;
        }

        const QByteArray header = m_receiveBuffer.left(headerEnd);
        qsizetype contentLength = -1;
        const QList<QByteArray> headerLines = header.split('\n');

        for (QByteArray line : headerLines) {
            line = line.trimmed();
            if (line.toLower().startsWith("content-length:")) {
                bool ok = false;
                contentLength = line.mid(sizeof("Content-Length:") - 1).trimmed().toLongLong(&ok);
                if (!ok) {
                    contentLength = -1;
                }
                break;
            }
        }

        if (contentLength < 0 || contentLength > kMaximumMessageBytes) {
            emit ErrorOccurred(QStringLiteral("LSP protocol error: invalid or oversized Content-Length header."));
            m_receiveBuffer.clear();
            return;
        }

        const qsizetype messageStart = headerEnd + 4;
        const qsizetype totalSize = messageStart + contentLength;
        if (m_receiveBuffer.size() < totalSize) {
            return;
        }

        const QByteArray payload = m_receiveBuffer.mid(messageStart, contentLength);
        m_receiveBuffer.remove(0, totalSize);

        QJsonParseError parseError{};
        const QJsonDocument document = QJsonDocument::fromJson(payload, &parseError);
        if (parseError.error != QJsonParseError::NoError || !document.isObject()) {
            emit ErrorOccurred(QStringLiteral("LSP protocol error: received invalid JSON-RPC message."));
            continue;
        }

        emit MessageReceived(document.object());
    }
}

} // namespace vox::ide::lsp
