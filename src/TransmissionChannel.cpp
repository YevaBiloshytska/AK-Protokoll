#include "TransmissionChannel.hpp"

TransmissionResult TransmissionChannel::transmit(
    const AkFrame& frame,
    TransmissionFaults& faults
) const
{
    TransmissionResult result;

    if (faults.dropNextFrame)
    {
        faults.dropNextFrame = false;
        result.frameDelivered = false;
        return result;
    }

    result.frame = frame;
    result.frameDelivered = true;

    if (faults.corruptNextFrame)
    {
        faults.corruptNextFrame = false;
        result.frame.bytes[3] ^= 0x01U;
    }

    return result;
}
