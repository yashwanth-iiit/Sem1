use("climate");

//Finding monthly average temperatures
db.temperatures.aggregate([
    {
        $addFields: {
          dateObj: { $dateFromString: { dateString: "$date"}},
          monthNum: {
            $month: { $dateFromString: { dateString: "$date"}}
          }
        }
    },
    {
        $group: {
            _id: {
                city: "$city",
                monthNum: "$monthNum",
                monthYear: {
                    $dateToString: {
                        format: "%b %Y",
                        date: "$dateObj"
                    }
                }
            },
            monthlyAvgTemp: {$avg: "$temp.avg_c"}
        }
    },
    {
        $project: {
            _id: 0,
            city: "$_id.city",
            monthNum: "$_id.monthNum",
            month: "$_id.monthYear",
            monthlyAvgTemp: { $round: ["$monthlyAvgTemp", 2]}
        }
    },
    {
        $sort: {
            city: 1,
            monthNum: 1
        }
    },
    {
        $project: {
            monthNum: 0
        }
    }
]);