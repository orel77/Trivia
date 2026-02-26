using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows.Navigation;
using Newtonsoft.Json;
using Newtonsoft.Json.Linq;

namespace ClientGUI
{
    public class JsonPacketSerializer
    {
        private static byte[] BuildBuffer<T>(T packet, byte code)
        {
            const int LEN_CODE_SIZE = 5; // Length of code and length bytes combined
            string json = JsonConvert.SerializeObject(packet);
            //string json = OTPCryptoAlgorithm.enqrypt(json);

            byte[] jsonBytes = Encoding.UTF8.GetBytes(json);
            uint length = (uint)jsonBytes.Length;
            byte[] buffer = new byte[LEN_CODE_SIZE + length];

            // Set the code
            buffer[0] = code;

            // Set the length bytes
            buffer[1] = (byte)((length >> 24) & 0xFF); // Most significant byte
            buffer[2] = (byte)((length >> 16) & 0xFF);
            buffer[3] = (byte)((length >> 8) & 0xFF);
            buffer[4] = (byte)(length & 0xFF); // Least significant byte

            // Copy the encrypted JSON bytes to the buffer
            Array.Copy(jsonBytes, 0, buffer, LEN_CODE_SIZE, length);

            return buffer;
        }


        public static byte[] SerializeAddQuestionRequest(byte code, string question, string op1, string op2, string op3, string op4, int correctA)
        {
            var json = new JObject
            {
                ["Question"] = question,
                ["Op1"] = op1,
                ["Op2"] = op2,
                ["Op3"] = op3,
                ["Op4"] = op4,
                ["correctAnsert"] = correctA
            };

            return BuildBuffer(json, code);
        }

        public static byte[] SerializeLoginRequest(string username, string password, byte code)
        {
            var json = new JObject
            {
                ["username"] = username,
                ["password"] = password
            };

            return BuildBuffer(json, code);
        }

        public static byte[] SerializeSignupRequest(string username, string password, string email, byte code)
        {
            var json = new JObject
            {
                ["username"] = username,
                ["password"] = password,
                ["email"] = email
            };

            return BuildBuffer(json, code);
        }

        public static byte[] SerializeGetPlayersInRoomRequest(int roomId, byte code)
        {
            var json = new JObject
            {
                ["roomId"] = roomId
            };

            return BuildBuffer(json, code);
        }

        public static byte[] SerializeJoinRoomRequest(int roomId, byte code)
        {
            var json = new JObject
            {
                ["roomId"] = roomId
            };

            return BuildBuffer(json, code);
        }

        public static byte[] SerializeCreateRoomRequest(string roomName, int maxUsers, int questionCount, int answerTimeout, byte code)
        {
            var json = new JObject
            {
                ["roomName"] = roomName,
                ["maxUsers"] = maxUsers,
                ["questionCount"] = questionCount,
                ["answerTimeout"] = answerTimeout
            };

            return BuildBuffer(json, code);
        }

        public static byte[] SerializeSubmitAnswerRequest(int answerId, byte code)
        {
            var json = new JObject
            {
                ["answerId"] = answerId
            };
           
           return BuildBuffer(json, code);
        }
    }
    
}
