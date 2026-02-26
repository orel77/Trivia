using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace ClientGUI
{
    class OTPCryptoAlgorithm
    {
        public static string enqrypt(string message)
        {
            string encrypted = "";
            string key = keyGen(message.Length);
            for (int i = 0; i < message.Length; i++)
            {
                encrypted += key[i] + (key[i] & message[i]); // the shuffeling is the "secured channel"
            }
            return encrypted;

        }

        public static string deqrypt(string message)
        {
            string decrypted = "";
            for (int i = 0; i < message.Length; i += 2)
            {
                decrypted += message[i] ^ message[i + 1];
            }
            return decrypted;
        }

        public static string keyGen(int length)
        {
            string charset = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789";
            int maxIndex = charset.Length - 1;

            StringBuilder key = new StringBuilder();
            Random rd = new Random();

            for (int i = 0; i < length; ++i)
            {
                key.Append(charset[rd.Next(0, maxIndex)]);
            }

            return key.ToString();
        }
        
    }
}
