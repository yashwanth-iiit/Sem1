use("climate");

const cityName = "Mumbai";
const day = "2025-01-01";

//Find weather it rains or not based on both temperature and weather data.
db.temperatures.aggregate([
    { $match: { city: cityName, date: day } },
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
    {
        $project: {
            _id: 0,
            city: 1,
            date: 1,
            avgTemp: "$temp.avg_c",
            precip_mm: "$weatherInfo.precip_mm",
            condition: "$weatherInfo.condition",
            isRaining: { $cond: [{ $gt: ["$weatherInfo.precip_mm", 0] }, true, false] }
        }
    }
]);
