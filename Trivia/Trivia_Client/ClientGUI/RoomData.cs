using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace ClientGUI
{
    public struct RoomData
    {
        public string RoomName { get; set; }
        public int Id { get; set; }
        public int Max { get; set; }
        public int NumOfQuestionsInGame { get; set; }
        public int TimePerQuestion { get; set; }
        public int IsActive { get; set; }
    }
}
