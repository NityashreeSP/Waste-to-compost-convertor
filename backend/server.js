const express = require("express");
const mongoose = require("mongoose");
const cors = require("cors");

const app = express();
app.use(cors());
app.use(express.json());
app.use(express.static(__dirname));
// 🔗 MongoDB Connection
mongoose.connect(
  "mongodb+srv://nityashreesp02_db_user:NyrIY6FJF5pOHqfU@cluster0.yqhqn3k.mongodb.net/compostDB?retryWrites=true&w=majority"
)
.then(() => console.log("MongoDB Connected"))
.catch(err => console.log(err));

// UPDATED Schema
const SensorSchema = new mongoose.Schema({
  temperature: Number,
  humidity: Number,
  moisture: Number,
  ph: Number,
  gas: Number,
  distance: Number,
  time: { type: Date, default: Date.now }
});

const Sensor = mongoose.model("Sensor", SensorSchema);

// ESP32 sends data here
app.post("/data", async (req, res) => {
  console.log("Received:", req.body);
  const data = new Sensor(req.body);
  await data.save();
  res.send("Saved");
});

// Website reads latest data
app.get("/data", async (req, res) => {
  const latest = await Sensor.findOne().sort({ _id: -1 });
  res.json(latest);
});

app.listen(3000, () => {
  console.log("Server running on port 3000");
});