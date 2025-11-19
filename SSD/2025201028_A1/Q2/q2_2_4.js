use("climate");

const cityName = "Mumbai";

db.temperatures.aggregate([
    { $match: { city: cityName } },
    {
        $lookup: {
            from: "weather",
            let: { city: "$city", date: "$date" },
            pipeline: [
                { $match: { $expr: { $and: [ { $eq: ["$city", "$$city"] }, { $eq: ["$date", "$$date"] } ] } } },
                { $project: { _id: 0, precip_mm: 1, condition: 1 } }
            ],
            as: "weatherInfo"
        }
    },
    { $unwind: "$weatherInfo" },
    { $addFields: { dateObj: { $dateFromString: { dateString: "$date" } } } },
    { $sort: { dateObj: 1 } },
    {
        $setWindowFields: {
            partitionBy: "$city",
            sortBy: { dateObj: 1 },
            output: {
                movingTemp7: {
                    $avg: "$temp.avg_c",
                    window: { documents: [-6, 0] }
                },
                movingRain7: {
                    $avg: "$weatherInfo.precip_mm",
                    window: { documents: [-6, 0] }
                }
            }
        }
    },
    {
        $project: {
            _id: 0,
            date: 1,
            avgTemp: "$temp.avg_c",
            movingTemp7: { $round: ["$movingTemp7", 2] },
            precip_mm: "$weatherInfo.precip_mm",
            movingRain7: { $round: ["$movingRain7", 2] },
            condition: "$weatherInfo.condition",
            isRaining: { $cond: [{ $gt: ["$weatherInfo.precip_mm", 0] }, true, false] }
        }
    }
]);
