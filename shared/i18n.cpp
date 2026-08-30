#include "i18n.h"

#include <QCoreApplication>
#include <QLibraryInfo>
#include <QLocale>
#include <QSettings>

namespace {

const char *const kSystemCode = "system";
const char *const kSettingsKey = "locale";

QString normalise(const QString &localeCode)
{
    return localeCode == QLatin1String(kSystemCode) ? QString() : localeCode;
}

}

I18n &I18n::instance()
{
    static I18n i18n;
    return i18n;
}

QVector<LanguageOption> I18n::languages()
{
    return {
        {QStringLiteral("en_GB"), QStringLiteral("English (UK)")},
        {QStringLiteral("zh_TW"), QStringLiteral("中文（台灣）")},
        {QStringLiteral("zh_CN"), QStringLiteral("中文（简体）")},
        {QStringLiteral("fr"), QStringLiteral("Français")},
        {QStringLiteral("de"), QStringLiteral("Deutsch")},
        {QStringLiteral("es"), QStringLiteral("Español")},
        {QStringLiteral("it"), QStringLiteral("Italiano")},
        {QStringLiteral("nl"), QStringLiteral("Nederlands")},
        {QStringLiteral("pt_BR"), QStringLiteral("Português (Brasil)")},
        {QStringLiteral("ja"), QStringLiteral("日本語")},
        {QStringLiteral("ko"), QStringLiteral("한국어")},
    };
}

bool I18n::isSupported(const QString &localeCode)
{
    if (normalise(localeCode).isEmpty()) {
        return true;
    }
    for (const LanguageOption &language : languages()) {
        if (language.code == localeCode) {
            return true;
        }
    }
    return false;
}

QString I18n::savedLanguage()
{
    return QSettings().value(QLatin1String(kSettingsKey)).toString();
}

void I18n::saveLanguage(const QString &localeCode)
{
    QSettings().setValue(QLatin1String(kSettingsKey), normalise(localeCode));
}

void I18n::setCatalog(const QString &catalog)
{
    m_catalog = catalog;
}

void I18n::apply(const QString &localeCode)
{
    QCoreApplication::removeTranslator(&m_app);
    QCoreApplication::removeTranslator(&m_qt);

    m_code = normalise(localeCode);
    const QLocale locale = m_code.isEmpty() ? QLocale::system() : QLocale(m_code);

    if (!m_catalog.isEmpty()
        && m_app.load(locale, m_catalog, QStringLiteral("_"), QStringLiteral(":/i18n"))) {
        QCoreApplication::installTranslator(&m_app);
    }

    const QString qtDir = QLibraryInfo::path(QLibraryInfo::TranslationsPath);
    if (m_qt.load(locale, QStringLiteral("qtbase"), QStringLiteral("_"), qtDir)) {
        QCoreApplication::installTranslator(&m_qt);
    }
}

QString I18n::currentLanguage() const
{
    return m_code;
}
