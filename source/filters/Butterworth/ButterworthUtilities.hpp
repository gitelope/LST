
#ifndef ButterworthUtilities_hpp
#define ButterworthUtilities_hpp

namespace lst
{

// discrete-time Butterworth LP filter order from stopband to band-edge frequency ratio,
// band-edge attenuation (dB), and stopband attenuation (dB)
int butterworthLowpassOrder (double bandedgeFrequency, double bandedgeAttenuation,
                             double stopbandFrequency, double stopbandAttenuation,
                             double sampleRate);

// discrete-time Butterworth LP filter **fractional** order from stopband to band-edge frequency ratio,
// band-edge attenuation (dB), and stopband attenuation (dB)
double butterworthLowpassFractionalOrder (double bandedgeFrequency, double bandedgeAttenuation,
                                          double stopbandFrequency, double stopbandAttenuation,
                                          double sampleRate);

// discrete-time LP filter cutoff frequency from order, stopband frequency (Hz), and stopband attenuation (dB)
double butterworthLowpassCutoff (int order,
                                 double stopbandFrequency, double stopbandAttenuation,
                                 double sampleRate);

} // end namespace lst

#endif
