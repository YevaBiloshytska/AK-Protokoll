#pragma once

#include "Types.hpp"

struct TransmissionFaults
{
    bool dropNextFrame{false};
    bool corruptNextFrame{false};
};

class TransmissionChannel
{
public:
    TransmissionResult transmit(
        const AkFrame& frame,
        TransmissionFaults& faults
    ) const;
};
