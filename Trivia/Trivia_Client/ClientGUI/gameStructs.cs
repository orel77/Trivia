using Newtonsoft.Json;
using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;


namespace ClientGUI
{
    public class GameResult
    {
        [JsonProperty("averageAnswerTime")]
        public double AverageAnswerTime { get; set; }

        [JsonProperty("correctAnswerCount")]
        public int CorrectAnswerCount { get; set; }

        [JsonProperty("finalScore")]
        public double FinalScore { get; set; }

        [JsonProperty("username")]
        public string Username { get; set; }

        [JsonProperty("wrongAnswerCount")]
        public int WrongAnswerCount { get; set; }


    }

    public class GetGameResultsResponse
    {
        [JsonProperty("status")]
        public string Status { get; set; }

        [JsonProperty("playerResults")]
        public List<GameResult> PlayerResults { get; set; }
    }
}
