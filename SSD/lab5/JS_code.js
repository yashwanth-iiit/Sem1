class Attendee{
    constructor(name, email){
        this.name = name;
        this.email = email;      
    }
}

class Event{
    constructor(eventName, date){
        this.eventName = eventName;
        this.date = date;
        this.registeredAttendees = new Set();
    }
    

    register(attendee){
        if(this.registeredAttendees.has(attendee.email)){
            return false;
        }
        else{
            this.registeredAttendees.add(attendee.email);
            return true;
        }
    }
}

const EventManager = {
    events: new Map(),

    createEvent(event){
        this.events.set(event.eventName, event);
    },

    getEventSummary: function(eventName) {
    if (! this || ! this . events ) {
    return "ERROR : INVALID_CONTEXT";
    }
    const event = this.events.get(eventName);
    if (event){
    return `SUMMARY : ${event.eventName}/${event.registeredAttendees.size}`;
    }
    return `ERROR : NOT_FOUND`;
    }
};

const jsConf = new Event("JS Conference", "2025-12-01");
const pythonSummit = new Event("Python Summit", "2025-12-15");

EventManager.createEvent(jsConf);
EventManager.createEvent(pythonSummit);

const a1 = new Attendee("Hiya Bhatt", "hiya@example.com");
const a2 = new Attendee("Kunal Bhosikar", "kunal@example.com");

jsConf.register(a1);
jsConf.register(a2);
jsConf.register(a1);

pythonSummit.register(a2);


