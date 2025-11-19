use("climate");

db.temperatures.aggregate([
    {
        $group: {
            _id: "$city",
            cityMaxTemp: { $max: "$temp.max_c" },
            cityMinTemp: { $min: "$temp.min_c" }
        }
    },
    {
        $facet: {
            hottest: [
                { $sort: { cityMaxTemp: -1}},
                { $limit: 1},
                { $project: { _id: 0, city: "$_id", temp: "$cityMaxTemp"}}
            ],
            coldest: [
                { $sort: { cityMinTemp: 1}},
                { $limit: 1},
                { $project: { _id: 0, city: "$_id", temp: "$cityMinTemp"}}
            ]
        }
    }
]);
