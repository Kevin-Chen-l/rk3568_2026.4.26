#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QUdpSocket>
#include <QDebug>
#include <QPainter>
#include <QImage>
#include <QDateTime>
#include <QThread>
#include <QLabel>

#include "adc_draw_wave.h"
#include "pango_fun.h"
#include "pcie_recv_thread.h"

//#include <opencv2/opencv.hpp>
//#include "opencv2/core.hpp"
//#include "opencv2/highgui.hpp"
//#include "opencv2/videoio.hpp"
//#include "opencv2/imgproc.hpp"


#define IMG_SIZE    1920*1080*2
namespace Ui {
class MainWindow; }

class MainWindow : public QMainWindow
{
    Q_OBJECT


signals:
    void newframe_ready(int index);

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    int dma_len=0;
    uchar* recv_buf;
    uchar* img_buf;
public slots:
    void dada_recv_to_dis();
    void rate_cacul();
    void display_newframe(int index);
private slots:
    void on_Key1_clicked();
    void timerEvent(QTimerEvent *event);
    void on_Gray_clicked();

    void on_connect_clicked();

    void on_save_clicked();

    void on_save_video_clicked();

    void on_cam1_clicked();

    void on_cam2_clicked();

    void on_dma_write_clicked();

    void on_dma_read_clicked();

    void recv_img_dis(int index);
    void on_pushButton_clicked();

private:
    uchar* send_buf;
    pango_fun *pango_device;

    pango_thread *pg_pcie_recv;
    int recvImageNum=0;
    int recvImageNum_pre=0;
    int buffer_index=0;
    QTimer* timer;
    QTimer* fps_timer;
    QTimer* capture_img;
    QPixmap pixmap;
    QPainter *painter; // 定义 QPainter
    //adc_draw_wave_thread *adc_thread;
    void paintEvent(QPaintEvent *event);
    Ui::MainWindow *ui;
    QByteArray Picture_Data;  //存储一帧图像的数据
    uchar *RGB_Buff;//视频显示区的rgb565格式图像数据
    uchar h_disp[2];
    uchar v_disp[2];
    int Len;
    QImage My_Image;
    QByteArray Rec_Data;
    int width;//分辨率
    int length;//分辨率
    int   display_h_disp;
    int   display_v_disp;
    uchar System_Mode; //0 关闭视频显示  1打开视频显示
    uchar System_Gray=1;
    uchar System_GrayScale=0;
    QString ip;
    QString port_buf;
    int port;
    int frameCount=0;

    unsigned int offset_addr=0;
    unsigned int send_offset_addr=0;
    unsigned int send_dma_times_cnt=0;
    unsigned int rd_dma_times_cnt=0;
//    Mat bmp;
//    CvCapture *capture;
//    VideoCapture video_capture;
};

//创建线程保存图片
class SaveImageThread : public QThread {
    Q_OBJECT

public:
    SaveImageThread(QLabel *label) : label(label) {}

protected:
    void run() override {
        QPixmap pixmap = label->grab();
        QString filePath = "D:/qt/prj/test_png";
        if (!filePath.isEmpty()) {
            static int num=0;
            filePath = filePath + "/pic_" + QString::number(num) + ".png";
            pixmap.save(filePath);
            num++;
            qDebug() << "保存成功：" << filePath;
        }
    }

private:
    QLabel *label;
};




#endif // MAINWINDOW_H
