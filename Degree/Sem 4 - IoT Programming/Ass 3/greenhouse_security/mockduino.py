import time

class MockArduino:
    def __init__(self):
        self.in_waiting = 1
        self.is_open = True
        self.counter = 0

        self.pattern=[ # Fake sensory data following [LDR, PIR] format
            "450,0", "452,0", "449,0", "450,0", "451,0",
            "450,1", "450,0", "415,1", "410,1", "412,1", 
            "410,1", "411,1", "850,1", "880,1", "865,1", 
            "870,1", "855,1", "450,0", "450,1", "450,0", 
            "450,1", "450,0", "380,0", "360,0", "330,0",
            "280,0", "230,0", "300,0", "350,0"
        ]
    
    def readline(self):
        time.sleep(1)
        data = self.pattern[self.counter % len(self.pattern)]
        self.counter += 1
        return data.encode("utf-8")
    
    def write(self, data):
        pass

    def close(self):
        self.is_open = False
