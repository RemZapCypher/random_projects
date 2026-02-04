#include<bits/stdc++.h>

#define MAX_SIZE 3

using namespace std;

struct Descriptor {
    int data; // Actual data here
    bool ready; // Driver says descriptor is ready (R-bit/OK bit)
    bool done;  // NIC says processing done (C-bit)
    bool warp; // End of ring (EL bit)
};

struct NICState {
    uint16_t status;
    uint16_t cmd;
    bool irq_pending;
};

#define SCB_STATUS_CX           0x8000 // 1000 0000 0000 0000 
#define SCB_STATUS_FR           0x4000 // 0100 0000 0000 0000
#define SCB_STATUS_CNA          0x2000 // 0010 0000 0000 0000
#define SCB_COMMAND_CUC_START   0x0010 // 0000 0000 0001 0000
#define SCB_COMMAND_ACK         0xF000 // 1111 0000 0000 0000

void raise_irq(NICState &nic)
{
    nic.irq_pending = true;
    cout << "NIC IRQ Raised" << endl;
}

void ack_irq(NICState &nic)
{
    nic.irq_pending = false;
    nic.status &= ~SCB_STATUS_CX; // clear CX when acknowledged
}

void nic_run_cu(NICState &nic)
{
    if((nic.cmd & SCB_COMMAND_ACK) == SCB_COMMAND_ACK)
    {
        nic.status &= ~(SCB_STATUS_CX | SCB_STATUS_FR);
        ack_irq(nic);
        nic.cmd = 0;
        return;
    }

    if(nic.cmd == SCB_COMMAND_CUC_START)
    {
        nic.status |= SCB_STATUS_CX;
        raise_irq(nic);
        nic.cmd = 0;
        cout << "NIC CU execute a command" << endl;
    }
}

void init_ring(Descriptor ring[], int size, int &h, int &t)
{
    h = 0;
    t = 0;

    for(int i = 0; i < size; i++)
    {
       ring[i].ready = false;
       ring[i].done = true; // free for driver
       ring[i].warp = (i == size -1); //last descriptor warps
    }
}

bool nic_driver_produce(Descriptor ring[], int &h, NICState &nic)
{
    Descriptor &d = ring[h];

    if(!d.done){
        cout << "Ring full: NIC has not consumed descriptors yet\n" << endl;
        return false;
    }

    int val;
    cout << "enter packet value: " << endl;
    cin >> val;

    d.data = val;
    d.ready = true;
    d.done = false;

    cout << "Driver: posted descriptor at " << h << endl;

    nic.cmd = SCB_COMMAND_CUC_START;

    h = (h+1)%MAX_SIZE;
    return true;
}

bool nic_hardware_consume(Descriptor ring[], int &t, NICState &nic)
{
    Descriptor &d = ring[t];
    if (!d.ready)
    {
        cout << "NIC: No new Descriptor" << endl;
        return false;
    }

    cout << "NIC: processing descriptor at " << t 
                << ", value = " << d.data << endl;

    d.ready = false;
    d.done = true;
    nic.status |= SCB_STATUS_FR;
    nic.status |= SCB_STATUS_CX;

    nic.irq_pending = true;
    cout << "NIC: IRQ Raised" << endl;
    nic_run_cu(nic);

    t = (t+1)%MAX_SIZE;
    return true;
}

void display_ring(Descriptor ring[], int h, int t, NICState &nic)
{
    cout << "NIC Descriptor Ring\n";
    for(int i = 0; i < MAX_SIZE; i++)
    {
        cout << "Index " << i
            << " data= " << ring[i].data
            << " ready= " << ring[i].ready
            << " done= " << ring[i].done
            << " warp= " << ring[i].warp;

        if (i == h) cout << "<-- head here";
        if (i == t) cout << "<-- tail here";
        cout << endl;
    }

    cout << "SCB Status = 0x" << hex << nic.status << dec << endl;
    cout << "IRQ pending = " << nic.irq_pending << endl;
}

int main()
{
    Descriptor ring[MAX_SIZE];
    NICState nic{};
    int choice;
    int head, tail;

    init_ring(ring,MAX_SIZE, head, tail);

    do
    {
        cout << "MENU" << endl;
        cout << "option 1: Insert Element" << endl;
        cout << "option 2: Delete Element" << endl;
        cout << "option 3: Display" << endl;
        cout << "option 4: Exit" << endl;

        cin >> choice;

        switch(choice)
        {
            case 1:
                if(ring[head].done){
                    nic_driver_produce(ring,head,nic);
                }
                else 
                {
                    cout << "ring full" << endl;
                }
                break;
            case 2:
                if (ring[tail].ready)
                {
                    nic_hardware_consume(ring,tail,nic);
                }
                else
                {
                    cout << "ring is empty" << endl;
                }
                break;
            case 3:
                display_ring(ring,head,tail,nic);
                break;
            case 4:
                cout << "done" << endl;
                break;
            default:
                cout << "wrong input" << endl;
        }
    }while(choice != 4);
}
