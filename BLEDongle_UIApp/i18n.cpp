#include "i18n.h"

#include <QCoreApplication>
#include <QLibraryInfo>
#include <QLocale>
#include <QSettings>

I18n &I18n::instance()
{
    static I18n i18n;
    return i18n;
}

I18n::I18n() = default;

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

void I18n::apply(const QString &localeCode)
{
    QCoreApplication::removeTranslator(&m_app);
    QCoreApplication::removeTranslator(&m_qt);

    const QLocale locale = localeCode.isEmpty() ? QLocale::system() : QLocale(localeCode);

    if (m_app.load(locale, QStringLiteral("BLEDongle_UIApp"), QStringLiteral("_"),
                   QStringLiteral(":/i18n"))) {
        QCoreApplication::installTranslator(&m_app);
    }

    const QString qtDir = QLibraryInfo::path(QLibraryInfo::TranslationsPath);
    if (m_qt.load(locale, QStringLiteral("qtbase"), QStringLiteral("_"), qtDir)) {
        QCoreApplication::installTranslator(&m_qt);
    }

    m_code = localeCode;
    QSettings().setValue(QStringLiteral("locale"), localeCode);
}

QString I18n::currentCode() const
{
    return m_code;
}
