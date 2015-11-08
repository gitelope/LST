close all, clear all, clc
format long
format compact
% I'm using milliseconds as if I were interpolating depthValues

startingValue = 0 % sec
desiredValues = [0.0002 -0.0002 0.00004 0 0.0001]% sec
framesPerBuffer = 12
frameRate = 48000 %frames/sec
framePeriod = 1/frameRate; % sec/frame
rawRateOfChange = 1 % sec/sec
maximumRateOfChange = rawRateOfChange * framePeriod % sec/frame

index = 0:framesPerBuffer*6;

%buffers = samples / framesPerBuffer

value = startingValue;
buffer = 0;

for i = index
    
    % simulating user turning slider
    buffer = floor(i / framesPerBuffer)
    if buffer+1 <= length(desiredValues)
        desiredValue = desiredValues(buffer+1); %started buffer at 0
    else
        desiredValue = desiredValues(end);
    end
    
    difference = desiredValue - value(end);

    if difference == 0 || abs(difference) < maximumRateOfChange
        value(end+1) = desiredValue;
    else
        value(end+1) = value(end) + sign(difference) * maximumRateOfChange;
    end
    
    
end

hold on
plot(index,value(2:end),'go-')
plot(-1,startingValue,'go')
xlabel('samples')
ylabel('value')
title('linear interpolation of values')

bufferIndices = find(mod(index,framesPerBuffer)==0);
bufferValues = value(bufferIndices+1);
plot(bufferIndices-1,bufferValues,'bo') % I use 0 as the starting index

for i = 1:length(desiredValues)
    plot([bufferIndices(i) bufferIndices(i+1)]-1, [desiredValues(i) desiredValues(i)],'r')
end
