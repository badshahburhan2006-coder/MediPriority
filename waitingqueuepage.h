
#ifndef WAITINGQUEUEPAGE_H
#define WAITINGQUEUEPAGE_H

#include "emergencypage.h"

class WaitingQueuePage : public EmergencyPage
{
public:

    explicit WaitingQueuePage(
        PatientManager *manager,
        QWidget *parent = nullptr);
};

#endif
