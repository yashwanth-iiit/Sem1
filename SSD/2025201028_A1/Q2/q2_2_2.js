use("climate");

// Top 5 Coldest Cities
db.temperatures.aggregate([
    {
        $group: {
            _id: "$city",
            avgMinTemp: { $avg: "$temp.min_c" }
        }
    },
    {
        $project: {
            _id: 0,
            city: "$_id",
            avgMinTemp: { $round: ["$avgMinTemp", 2] }
        }
    },
    { $sort: { avgMinTemp: 1 } },
    { $limit: 5 }
]);