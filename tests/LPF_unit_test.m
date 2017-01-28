clear; close all; clc;

format compact

f = 1/(2*pi)
RC = 1/(2*pi*f)
sr = 1
samplePeriod = 1/sr;
alpha = samplePeriod/(samplePeriod+RC)

x = [0 32 64 96 64 32];
y_minus1 = 0;

for n = 0 : length(x) - 1
    if n == 0
        y(1) = y_minus1 + alpha * (x(1)-y_minus1);
    else
        y(n+1) = y(n) + alpha * (x(n+1)-y(n));
    end
end

x
y