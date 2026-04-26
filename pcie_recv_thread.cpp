#include "pcie_recv_thread.h"
#include "pango_fun.h"

pango_thread::pango_thread(QObject *parent) : QThread(parent)
{

    recv_buf    =   new uchar[img_w_size*img_h_size*2]  ;

}



void pango_thread::run()
{
    while(!stopped)
    {


    }




}




