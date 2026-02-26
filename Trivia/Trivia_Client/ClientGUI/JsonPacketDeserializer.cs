using System;
using System.Collections.Generic;
using System.Linq;
using System.Numerics;
using System.Text;
using System.Windows;
using Microsoft.VisualBasic;
using Newtonsoft.Json;
using Newtonsoft.Json.Linq;
using static System.Formats.Asn1.AsnWriter;

namespace ClientGUI
{
    public class JsonPacketDeserializer
    {

        private static JObject CutTheBuffer(byte[] buffer)
        {
            if (buffer.Length < 5)
            {
                throw new ArgumentException("Buffer is too short to contain valid data.");
            }
            byte[] lenInBytes = new byte[4];
            lenInBytes[0] = buffer[1];
            lenInBytes[1] = buffer[2];
            lenInBytes[2] = buffer[3];
            lenInBytes[3] = buffer[4];
            int length = BitConverter.ToInt32(lenInBytes.Reverse().ToArray(), 0);

            if (buffer.Length < 5 + length)
            {
                throw new ArgumentException("Buffer does not contain enough data for the specified length.");
            }

            string jsonData = Encoding.UTF8.GetString(buffer, 5, length);
            //jsonData = OTPCryptoAlgorithm.deqrypt(jsonData);
            JObject json = JObject.Parse(jsonData);
            return json;
        }

        public static RoshBeRoshResponse Deserialize1v1(byte[] buffer)
        {
            JObject jsonObject = CutTheBuffer(buffer);

            RoshBeRoshResponse rbrR = new RoshBeRoshResponse();
            rbrR.status = int.Parse(jsonObject["status"].ToString());
            rbrR.answerTimeout = int.Parse(jsonObject["answerTimeout"].ToString());
            rbrR.hasGameBegun = int.Parse(jsonObject["hasGameBegun"].ToString());
            rbrR.questionCount = int.Parse(jsonObject["questionCount"].ToString());
            return rbrR;
        }


        public static int DeserializeAddQuestionResponse(byte[] buffer)
        {
            JObject jsonObject = CutTheBuffer(buffer);
            return int.Parse(jsonObject["status"].ToString());
        }

        public static string DeserializeErrorResponse(byte[] buffer)
        {
            JObject jsonObject = CutTheBuffer(buffer);
            return jsonObject["message"].ToString();
        }


        public static int DeserializeLoginResponse(byte[] buffer)
        {
            JObject jsonObject = CutTheBuffer(buffer);
            return int.Parse(jsonObject["status"].ToString());
        }


        public static int DeserializeSignupResponse(byte[] buffer)
        {
            JObject jsonObject = CutTheBuffer(buffer);
            return  int.Parse(jsonObject["status"].ToString());
        }


        public static List<RoomData> DeserializeGetRoomsResponse(byte[] buffer)
        {
            JObject jsonObject = CutTheBuffer(buffer);

            if (jsonObject.TryGetValue("rooms", out JToken roomsToken) && roomsToken is JArray roomsArray)
            {
                List<RoomData> rooms = new List<RoomData>();

                foreach (var room in roomsArray)
                {
                    RoomData roomData = new RoomData
                    {
                        RoomName = room["name"].ToString(),
                        Id = int.Parse(room["id"].ToString()),
                        Max = int.Parse(room["maxPlayers"].ToString()),
                        NumOfQuestionsInGame = int.Parse(room["numOfQuestionsInGame"].ToString()),
                        TimePerQuestion = int.Parse(room["timePerQuestion"].ToString()),
                        IsActive = int.Parse(room["isActive"].ToString())
                    };

                    rooms.Add(roomData);
                }

                return rooms;
            }

            return new List<RoomData>();
        }


        public static RoomState DeserializeGetRoomStateResponse(byte[] buffer)
        {
            RoomState roomState = new RoomState();
            JObject jsonObject = CutTheBuffer(buffer);

            roomState.status = int.Parse(jsonObject["status"].ToString());
            roomState.hasGameBegun = int.Parse(jsonObject["hasGameBegun"].ToString());
            roomState.players = jsonObject["players"].ToString();
            roomState.questionsCount = int.Parse(jsonObject["questionCount"].ToString());
            roomState.answerTimeout = int.Parse(jsonObject["answerTimeout"].ToString());

            return roomState;
        }


        public static List<Score> DeserializeGetHighScoreResponse(byte[] buffer)
        {
            JObject jsonObject = CutTheBuffer(buffer);
            JArray scoresArray = (JArray)jsonObject["HighScores"];
            List<Score> scores = new List<Score>();
            int rank = 1;

            foreach (var score in scoresArray)
            {
                scores.Add(new Score
                {
                    UserName = score["user_name"].ToString(),
                    Rank = rank,
                    FinalScore = int.Parse(score["final_score"].ToString())
                });
                rank++;
            }
            return scores;
        }


        public static string DeserializeGetPlayersInRoomResponse(byte[] buffer)
        {
            JObject jsonObject = CutTheBuffer(buffer);
            return jsonObject["PlayersInRoom"].ToString();
        }


        public static int DeserializeJoinRoomResponse(byte[] buffer)
        {
            JObject jsonObject = CutTheBuffer(buffer);
            return int.Parse(jsonObject["status"].ToString());
        }


        public static int DeserializeCreateRoomResponse(byte[] buffer)
        {
            JObject jsonObject = CutTheBuffer(buffer);
            return int.Parse(jsonObject["status"].ToString());
        }


        public static List<string> DeserializeGetPersonalStatsResponse(byte[] buffer)
        {
            JObject jsonObject = CutTheBuffer(buffer);
            string averageAnswerTime = jsonObject["AverageAnswerTime"].ToString();
            string numberOfCorrectAnswers = jsonObject["NumberOfCorrectAnswers"].ToString();
            string numberOfTotalAnswers = jsonObject["NumberOfTotalAnswers"].ToString();
            string numberOfPlayersGames = jsonObject["NumberOfPlayersGames"].ToString();

            return new List<string> { averageAnswerTime, numberOfCorrectAnswers, numberOfTotalAnswers, numberOfPlayersGames };
        }

        public static QuestionData DeserializeQuestionData(byte[] buffer)
        {
            JObject jsonObject = CutTheBuffer(buffer);
            QuestionData qd = new QuestionData();
            qd.question = jsonObject["question"].ToString();
            JObject answers = JObject.Parse(jsonObject["answers"].ToString());
            qd.answer1 = answers["1"].ToString();
            qd.answer2 = answers["2"].ToString();
            qd.answer3 = answers["3"].ToString();
            qd.answer4 = answers["4"].ToString();

            return qd;
        }

        public static int DeserializeSubmitAnswerResponse(byte[] buffer)
        {
            JObject jsonObject = CutTheBuffer(buffer);
            return int.Parse(jsonObject["status"].ToString());
        }

        public static GetGameResultsResponse DeserializeGameResultsResponse(byte[] buffer)
        {
            string jsonString = CutTheBuffer(buffer).ToString();
            GetGameResultsResponse response = JsonConvert.DeserializeObject<GetGameResultsResponse>(jsonString);
            return response;
        }

        public static int DeserializeLeaveGameResponse(byte[] buffer)
        {
            JObject jsonObject = CutTheBuffer(buffer);
            return int.Parse(jsonObject["status"].ToString());
        }

    }
}



