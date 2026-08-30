#include "console.h"
#include "core.h"
#include "i18n.h"

#include <QCommandLineParser>
#include <QCoreApplication>
#include <QStringConverter>
#include <QStringList>
#include <QTextStream>
#include <cstdio>
#include <optional>

namespace {

// The parser's own help text has to be translated, so the language must be
// known before the parser is built. Hence this scan ahead of process().
std::optional<QString> requestedLanguage(const QStringList &args)
{
    const QString flag = QStringLiteral("--language");
    for (int i = 1; i < args.size(); ++i) {
        const QString &arg = args.at(i);
        if (arg == flag || arg == QLatin1String("-l")) {
            return i + 1 < args.size() ? args.at(i + 1) : QString();
        }
        if (arg.startsWith(flag + QLatin1Char('='))) {
            return arg.mid(flag.size() + 1);
        }
    }
    return std::nullopt;
}

// A locale in the environment is an explicit instruction, so it outranks the
// language the UI saved. QLocale::system() is derived from these variables,
// so an empty language code is enough to honour them.
bool localeSetInEnvironment()
{
    for (const char *name : {"LC_ALL", "LC_MESSAGES", "LANG"}) {
        if (!qEnvironmentVariable(name).isEmpty()) {
            return true;
        }
    }
    return false;
}

void write(FILE *file, const QString &text)
{
    const QByteArray bytes = text.toUtf8();
    fwrite(bytes.constData(), 1, static_cast<size_t>(bytes.size()), file);
}

int listLanguages()
{
    QTextStream out(stdout);
    out.setEncoding(QStringConverter::Utf8);
    out << QStringLiteral("system") << '\t' << Console::tr("System default") << '\n';
    for (const LanguageOption &language : I18n::languages()) {
        out << language.code << '\t' << language.nativeName << '\n';
    }
    return 0;
}

}

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);
    QCoreApplication::setApplicationName(QStringLiteral("Bluetooth Master"));
    QCoreApplication::setApplicationVersion(QStringLiteral("0.1.0"));
    QCoreApplication::setOrganizationName(QStringLiteral("Bluetooth Master"));

    I18n::instance().setCatalog(QStringLiteral("BLEDongle_ConsoleApp"));

    const std::optional<QString> language = requestedLanguage(QCoreApplication::arguments());
    if (language && !I18n::isSupported(*language)) {
        write(stderr, QStringLiteral("Unknown language: %1\n").arg(*language));
        return 1;
    }
    // Precedence: --language (this run only), then the environment locale, then
    // the language saved by the UI. Writing the saved language is the UI's job.
    const QString fallback = localeSetInEnvironment() ? QString() : I18n::savedLanguage();
    I18n::instance().apply(language.value_or(fallback));

    QCommandLineParser parser;
    parser.setApplicationDescription(
        Console::tr("Bluetooth Master core. The Qt UI drives this program; "
                    "it does not implement USB, HCI, or adapter logic itself."));
    parser.addHelpOption();
    parser.addVersionOption();
    parser.addOption(
        {{QStringLiteral("json")}, Console::tr("Write machine-readable JSON to stdout.")});
    parser.addOption(
        {{QStringLiteral("language"), QStringLiteral("l")},
         Console::tr("Language (same codes as the UI). Default: saved UI language, or system."),
         QStringLiteral("code")});
    parser.addOption(
        {{QStringLiteral("list-languages")}, Console::tr("List language codes and exit.")});
    parser.addPositionalArgument(QStringLiteral("command"), Console::tr("status (default)"),
                                 QStringLiteral("[status]"));
    parser.process(app);

    if (parser.isSet(QStringLiteral("list-languages"))) {
        return listLanguages();
    }

    const QStringList positional = parser.positionalArguments();
    const QString command = positional.isEmpty() ? QStringLiteral("status") : positional.first();
    if (command != QLatin1String("status")) {
        write(stderr, Console::tr("Unknown command: %1\n").arg(command));
        return 1;
    }

    const Snapshot snapshot = currentSnapshot();
    const QString output = parser.isSet(QStringLiteral("json")) ? snapshotToJson(snapshot)
                                                                : snapshotToText(snapshot);
    write(stdout, output);
    if (!output.endsWith(QLatin1Char('\n'))) {
        fputc('\n', stdout);
    }
    return 0;
}
