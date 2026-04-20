alertAPIKey = "CX4UWRVRGDTNFT3L";

readChannelID = 3315323;

heartRate = thingSpeakRead(readChannelID,'Fields',1,'NumPoints',1);

if heartRate > 120
    message = sprintf('ALERT! Heart Rate is %.2f BPM', heartRate);
    
    webwrite('https://api.thingspeak.com/alerts/send', ...
        'api_key', alertAPIKey, ...
        'body', message);
end