#ifndef I18N_H
#define I18N_H

#include <QString>
#include <QTranslator>
#include <QVector>

struct LanguageOption
{
    QString code;
    QString nativeName;
};

// Language codes are the empty string (or "system") for the system locale,
// otherwise one of the codes in languages(). Both programs share one catalog
// list and one saved choice, so the console follows the language set in the UI.
class I18n
{
public:
    static I18n &instance();

    static QVector<LanguageOption> languages();
    static bool isSupported(const QString &localeCode);
    static QString savedLanguage();
    static void saveLanguage(const QString &localeCode);

    void setCatalog(const QString &catalog);
    void apply(const QString &localeCode);
    QString currentLanguage() const;

private:
    I18n() = default;

    QTranslator m_app;
    QTranslator m_qt;
    QString m_catalog;
    QString m_code;
};

#endif
