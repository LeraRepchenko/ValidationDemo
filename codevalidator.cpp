#include "codevalidator.h"

#include <QRegularExpression>

CodeValidator::CodeValidator(QObject *parent)
    : QValidator(parent)
{
}

QValidator::State CodeValidator::validate(QString &input, int &pos) const
{
    Q_UNUSED(pos)

    // Приводим регистр на месте: пользователю не нужно держать Shift.
    input = input.toUpper();

    if (input.isEmpty()) // пустое поле ещё не ошибка
        return Intermediate;

    static const QRegularExpression full(QStringLiteral("^[A-Z]{2}-[0-9]{4}$"));
    if (full.match(input).hasMatch())
        return Acceptable;

    // Частичный ввод: буквы, затем дефис, затем цифры в пределах длины.
    // Без этого состояния набрать код было бы невозможно: каждая неполная
    // строка считалась бы непригодной.
    static const QRegularExpression partial(
        QStringLiteral("^[A-Z]{0,2}(-[0-9]{0,4})?$"));
    if (partial.match(input).hasMatch())
        return Intermediate;

    return Invalid;
}
