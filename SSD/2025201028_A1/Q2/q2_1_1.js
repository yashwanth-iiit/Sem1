use("climate");

//Finding avg daily temperatures
db.temperatures.aggregate([
    {
        $project: {
            _id: 0,
            city: 1,
            date: 1,
            avgTemp: "$temp.avg_c"
        }
    },
    {
        $sort: {
            city: 1,
            date: 1
        }
    }
]);