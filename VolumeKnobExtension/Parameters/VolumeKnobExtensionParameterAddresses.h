//
//  VolumeKnobExtensionParameterAddresses.h
//  VolumeKnobExtension
//
//  Created by Michael Jancsy on 2/25/26.
//

#pragma once

#include <AudioToolbox/AUParameters.h>

typedef NS_ENUM(AUParameterAddress, VolumeKnobExtensionParameterAddress) {
    gain = 0
};
