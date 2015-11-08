clear; close all; clc;

format compact

f = 1/(2*pi)
RC = 1/(2*pi*f)
sr = 1
samplePeriod = 1/sr;
alpha = samplePeriod/(samplePeriod+RC)

x = 32 * [0 1 2 3 2 1];
y_minus1 = 0;
x_minus1 = 0;

for n = 0 : length(x) - 1
    if n == 0
        y(1) = alpha * (y_minus1 + x(1) - x_minus1);
        
    else
        y(n+1) = alpha * (y(n) + x(n+1) - x(n));
    end
end

x
y