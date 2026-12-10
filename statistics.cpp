#include "statistics.h"

#include <QDebug>

bool Statistics::summarize(const QList<double> &values, Summary *out, QString *error)
{
    // Контракт вызывающего кода: указатель результата обязан быть задан.
    // Это проверка правильности кода, а не данных пользователя, поэтому
    // Q_ASSERT_X, а не qWarning(): в итоговой сборке проверка исчезает.
    Q_ASSERT_X(out != nullptr, "Statistics::summarize",
               "указатель результата не задан");

    if (values.isEmpty()) {
        // Пустой набор — допустимое состояние данных. Это не повод для
        // аварийной остановки: сообщаем об отказе и работаем дальше.
        if (error)
            *error = QStringLiteral("Набор значений пуст: сводку посчитать нельзя");
        qWarning() << "Сводка отклонена: пустой набор";
        return false;
    }

    const int count = static_cast<int>(values.size());
    double total = 0.0; // инициализация обязательна
    double minimum = values.first();
    double maximum = values.first();

    for (int i = 0; i < count; ++i) { // строгое сравнение, без выхода за границу
        const double value = values.at(i);
        total += value;
        if (value < minimum)
            minimum = value;
        if (value > maximum)
            maximum = value;
    }

    Summary summary;
    summary.count = count;
    summary.total = total;
    summary.average = total / count;
    summary.minimum = minimum;
    summary.maximum = maximum;

    // Постусловие: число учтённых значений совпадает с размером набора.
    // В итоговой сборке строка исчезает и на логику не влияет.
    Q_ASSERT(summary.count == static_cast<int>(values.size()));

    *out = summary;
    if (error)
        error->clear();
    qDebug() << "Сводка посчитана: значений" << summary.count << "сумма"
             << summary.total;
    return true;
}
