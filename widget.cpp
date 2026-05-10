#include "widget.h"
#include "ui_widget.h"
#include <QPainter>
#include <QStatusBar>//QStatusBar 是状态栏
#include <QLabel>//QLabel 是文字标签
#include <QPen>
#include <QPointF>

Widget::Widget(QWidget *parent)
    : QWidget(parent)// 调用父类构造函数
    , ui(new Ui::Widget)// 创建 UI 对象
    ,m_currentValue(0)
{
    ui->setupUi(this);//setupUi 会把你在 widget.ui 里拖拽设计的界面，真正创建出来并放到当前窗口上。没有这行，界面是空的。

    setWindowTitle("Shared Memory Monitor");//设置窗口标题。
    resize(900, 600);           // 设置窗口大小


    Sleep(1000);

    //创建一个定时器对象。this 表示这个定时器的父对象是当前窗口，窗口销毁时定时器自动销毁（不用手动 delete）。
     m_timer = new QTimer(this);

     // 连接信号槽：定时器超时 → 调用 updateData()
    connect(m_timer,&QTimer::timeout,this,&Widget::updateData);
     //参数	含义	本例
     //第1个	谁发出信号	m_timer 定时器
     //第2个	什么信号     &QTimer::timeout 超时信号
     //第3个	谁接收信号	this 当前窗口
     //第4个	哪个槽函数	&Widget::updateData
    //启动定时器，每隔 100 毫秒 超时一次。超时就会发出 timeout 信号。
    m_timer->start(100);


    ui->statusLabel->setText("Waiting for writer.exe...");
}

Widget::~Widget()
{
    delete ui;
    //析构函数，删除 ui 对象。m_timer 不需要手动 delete，因为 this 会帮我们删。
}
void Widget::updateData() {
    readFromSharedMemory();// 从共享内存读数据

    // 把当前值追加到历史数组
    m_dataPoints.append(m_currentValue);
    if(m_dataPoints.size() > 100){
        m_dataPoints.removeFirst();
    }


    // 触发重绘曲线
    // 刷新界面（触发 paintEvent）
    update();
}

void Widget::readFromSharedMemory() {
    try {
        SharedMemoryManager shm(SHM_NAME, sizeof(RingBuffer));
        RingBuffer* ring = shm.getAs<RingBuffer>();
        if (ring) {
            int lastIndex = (ring->writeIndex - 1 + BUFFER_SIZE) % BUFFER_SIZE;
            m_currentValue = ring->data[lastIndex];
            ui->valueLabel->setText(QString("Value: %1").arg(m_currentValue));
            ui->statusLabel->setText(QString("W=%1 R=%2").arg(ring->writeIndex).arg(ring->readIndex));
        } else {
            ui->statusLabel->setText("RingBuffer is null!");
        }
    } catch (const std::exception& e) {
        ui->statusLabel->setText(QString("Error: %1").arg(e.what()));
    }
}
void Widget::paintEvent(QPaintEvent *event){

    // 告诉编译器"我知道这个参数没用，别警告"
    Q_UNUSED(event);

    //创建一个绘图器，在 this 窗口上画图
    QPainter painter(this);

    // 抗锯齿，让线条平滑
    painter.setRenderHint(QPainter::Antialiasing);

    //rect()：返回窗口的矩形区域
    //fillRect(... Qt::white)：把整个窗口填充成白色
    painter.fillRect(rect(),Qt::white);


    //检查是否有数据 如果没有数据，显示文字并返回。
    if (m_dataPoints.isEmpty()) {
        painter.drawText(rect(), Qt::AlignCenter, "No data yet...");
        return;
    }


    //如果有数据
    //窗口大小是 900x600，减去上下左右各 50，绘图区域是 800x500
    int margin = 50;  // 边距，给坐标轴留空间
    int width = this->width() - 2 * margin;   // 绘图区域宽度
    int height = this->height() - 2 * margin; // 绘图区域高度

    //找最大值和最小值（用于缩放）
    //std::max_element：返回指向最大值的迭代器，* 取值
    int maxVal = *std::max_element(m_dataPoints.begin(), m_dataPoints.end());
    int minVal = *std::min_element(m_dataPoints.begin(), m_dataPoints.end());
    if (maxVal == minVal) {
        //如果所有值相等（比如全是0），maxVal == minVal，后面计算时会除以0，所以强制把 maxVal 加
        maxVal = minVal + 1;  // 避免除以0
    }


    //画坐标轴

    painter.setPen(QPen(Qt::black, 2));//setPen：设置画笔颜色和粗细
    painter.drawLine(margin, margin, margin, margin + height); // Y轴 drawLine(x1, y1, x2, y2)：画一条线
    painter.drawLine(margin, margin + height, margin + width, margin + height); // X轴
    // Y 轴：从 (margin, margin) 到 (margin, margin+height)
    // X 轴从 (margin, margin+height) 到 (margin+width, margin+height)

    //画刻度标签
    //drawText(x, y, 文字)：在指定位置画文字
    //QPainter 的坐标原点在左上角，y 轴向下为正
    painter.setPen(Qt::black);
    painter.drawText(margin - 35, margin + height, QString("%1").arg(minVal));
    painter.drawText(margin - 35, margin, QString("%1").arg(maxVal));
    painter.drawText(margin + width - 30, margin + height + 25, "Time");
    painter.drawText(margin - 40, margin + height / 2, "Value");


    //画曲线（核心！）
    QPen pen(Qt::blue,2);
    painter.setPen(pen);

    int n =m_dataPoints.size();
    for(int i = 0;i < n -1;i++){
        //计算当前点坐标
        int x1 = margin + i*width / (n -1);
        int y1 = margin + height - (m_dataPoints[i] - minVal) * height / (maxVal - minVal);

        // 计算下一个点坐标
        int x2 = margin + (i + 1) * width / (n - 1);
        int y2 = margin + height - (m_dataPoints[i + 1] - minVal) * height / (maxVal - minVal);

        painter.drawLine(x1, y1, x2, y2);

        painter.setPen(QPen(Qt::red, 1));
        painter.drawText(width - 100, 30, QString("Current: %1").arg(m_currentValue));//在右上角显示当前最新数值
    }

}
