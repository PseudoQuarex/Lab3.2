#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>

class QLineEdit;
class QSpinBox;
class QSlider;
class QGridLayout;
class NumbersModel;

// Представление: каждое число показывается и редактируется в трёх компонентах
// (QLineEdit, QSpinBox, QSlider). Форма не хранит и не проверяет числа сама:
// все правки отправляются в модель, а показанное берётся из модели.
class Widget : public QWidget
{
    Q_OBJECT

public:
    explicit Widget(NumbersModel &model, QWidget *parent = nullptr);

private slots:
    void onModelChanged();

private:
    struct Row {
        QLineEdit *edit;
        QSpinBox *spin;
        QSlider *slider;
    };

    void createColumn(QGridLayout *layout, int index, const QString &title);
    void onLineEditFinished(int index);
    void applyEdit(int index, int value);   // отправить правку в модель
    int modelValue(int index) const;
    void showValues();                      // перерисовать компоненты по модели

    NumbersModel &m_model;
    Row m_rows[3];
    int m_updateCount;
    bool m_signalReceived;   // пришло ли уведомление от модели во время правки
};

#endif // WIDGET_H