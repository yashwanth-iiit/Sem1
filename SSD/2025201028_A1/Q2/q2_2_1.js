use("climate");

// Top 5 Hottest Cities
db.temperatures.aggregate([
    {
        $group: {
            _id: "$city",
            avgMaxTemp: { $avg: "$temp.max_c" },
        }
    },
    {
        $project: {
            _id: 0,
            city: "$_id",
            avgMaxTemp: { $round: ["$avgMaxTemp", 2] },
        }
    },
    { $sort: { avgMaxTemp: -1 } },
    { $limit: 5 }
]);