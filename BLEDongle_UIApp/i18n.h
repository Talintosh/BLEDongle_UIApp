#ifndef I18N_H
#define I18N_H

#include <QObject>
#include <QString>
#include <QTranslator>
#include <QVector>

struct LanguageOption
{
    QString code;
    QString nativeName;
};

class I18n : public QObject
{
    Q_OBJECT

public:
    static I18n &instance();

    static QVector<LanguageOption> languages();

    void apply(const QString &localeCode);
    QString currentCode() const;

private:
    I18n();

    QTranslator m_app;
    QTranslator m_qt;
    QString m_code;
};

#endif
