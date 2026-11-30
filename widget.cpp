#include "widget.h"
#include "numbersmodel.h"

#include <QDebug>
#include <QFont>
#include <QGridLayout>
#include <QLabel>
#include <QLineEdit>
#include <QSignalBlocker>
#include <QSlider>
#include <QSpinBox>

namespace {
// крупная подпись над столбцами ("A", "<=", "B" ...)
QLabel *createBigLabel(const QString &text, QWidget *parent)
{
    QLabel *label = new QLabel(text, parent);
    QFont font = label->font();
    font.setPointSize(36);
    label->setFont(font);
    label->setAlignment(Qt::AlignCenter);
    return label;
}
}

Widget::Widget(NumbersModel &model, QWidget *parent)
    : QWidget(parent),
    m_model(model),
    m_updateCount(0),
    m_signalReceived(false)
{
    setWindowTitle("Lab 3.2 - MVC");

    // Макет как в методичке: сверху "A <= B <= C", под каждой буквой столбец
    // из поля ввода, счётчика и ползунка.
    QGridLayout *layout = new QGridLayout(this);
    layout->setContentsMargins(24, 12, 24, 24);
    layout->setHorizontalSpacing(12);
    layout->setVerticalSpacing(10);

    createColumn(layout, 0, "A");
    createColumn(layout, 1, "B");
    createColumn(layout, 2, "C");

    layout->addWidget(createBigLabel("<=", this), 0, 1);
    layout->addWidget(createBigLabel("<=", this), 0, 3);

    // три основных столбца одинаковой ширины, столбцы со знаками "<=" узкие
    layout->setColumnStretch(0, 1);
    layout->setColumnStretch(2, 1);
    layout->setColumnStretch(4, 1);
    layout->setColumnMinimumWidth(0, 130);
    layout->setColumnMinimumWidth(2, 130);
    layout->setColumnMinimumWidth(4, 130);

    // подписываемся на модель и один раз показываем её начальное состояние
    connect(&m_model, &NumbersModel::changed, this, &Widget::onModelChanged);
    showValues();
}

void Widget::createColumn(QGridLayout *layout, int index, const QString &title)
{
    const int column = index * 2;   // между столбцами оставлено место под "<="

    Row &row = m_rows[index];
    row.edit = new QLineEdit(this);
    row.spin = new QSpinBox(this);
    row.slider = new QSlider(Qt::Horizontal, this);

    // пределы берутся из модели: сама форма их не хранит
    row.spin->setRange(m_model.minValue(), m_model.maxValue());
    row.slider->setRange(m_model.minValue(), m_model.maxValue());
    // значение из spinbox отправляется по Enter или уходу фокуса,
    // а не после каждой набранной цифры
    row.spin->setKeyboardTracking(false);
    // деления под ползунком, как в макете
    row.slider->setTickPosition(QSlider::TicksBelow);
    row.slider->setTickInterval(10);

    layout->addWidget(createBigLabel(title, this), 0, column);
    layout->addWidget(row.edit, 1, column);
    layout->addWidget(row.spin, 2, column);
    layout->addWidget(row.slider, 3, column);

    // любая правка уходит в модель
    connect(row.edit, &QLineEdit::editingFinished, this,
            [this, index]() { onLineEditFinished(index); });
    connect(row.spin, QOverload<int>::of(&QSpinBox::valueChanged), this,
            [this, index](int value) { applyEdit(index, value); });
    connect(row.slider, &QSlider::valueChanged, this,
            [this, index](int value) { applyEdit(index, value); });
}

void Widget::onLineEditFinished(int index)
{
    const QString text = m_rows[index].edit->text().trimmed();

    // уход фокуса без изменений: делать ничего не нужно
    if (text == QString::number(modelValue(index)))
        return;

    bool ok = false;
    const int value = text.toInt(&ok);
    if (!ok) {
        // пустое поле или не число: возвращаем значение из модели
        showValues();
        return;
    }
    applyEdit(index, value);
}

void Widget::applyEdit(int index, int value)
{
    m_signalReceived = false;

    switch (index) {
    case 0: m_model.setA(value); break;
    case 1: m_model.setB(value); break;
    case 2: m_model.setC(value); break;
    }

    // Если модель отвергла или скорректировала правку так, что её значения не
    // изменились, уведомления не будет, а в поле осталось то, что ввёл пользователь.
    // Тогда возвращаем в компоненты то, что реально хранится в модели.
    if (!m_signalReceived)
        showValues();
}

void Widget::onModelChanged()
{
    m_signalReceived = true;
    showValues();
}

int Widget::modelValue(int index) const
{
    switch (index) {
    case 0: return m_model.a();
    case 1: return m_model.b();
    default: return m_model.c();
    }
}

void Widget::showValues()
{
    ++m_updateCount;
    qDebug() << "Обновление формы №" << m_updateCount;

    for (int i = 0; i < 3; ++i) {
        const int value = modelValue(i);

        // блокируем сигналы компонентов, чтобы обновление не вызывало новые правки
        QSignalBlocker b1(m_rows[i].edit);
        QSignalBlocker b2(m_rows[i].spin);
        QSignalBlocker b3(m_rows[i].slider);

        m_rows[i].edit->setText(QString::number(value));
        m_rows[i].spin->setValue(value);
        m_rows[i].slider->setValue(value);
    }

}