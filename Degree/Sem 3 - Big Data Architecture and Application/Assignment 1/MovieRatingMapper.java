package movierating;

import java.io.IOException;

import org.apache.hadoop.io.FloatWritable;
import org.apache.hadoop.io.LongWritable;
import org.apache.hadoop.io.Text;
import org.apache.hadoop.mapreduce.Mapper;

public class MovieRatingMapper extends Mapper<LongWritable, Text, Text, FloatWritable>{
	
	// Declared here prevent declaration in every loop.
	private Text genre = new Text();
	private FloatWritable likes = new FloatWritable();
	
	@Override
	public void map(LongWritable key, Text value, Context context)
	throws IOException, InterruptedException{
		String line = value.toString();
		String[] columns = line.split(",");
		
		// Skip header row
		if (line.startsWith("color")){
			return;
		}
		
		// Store color, genre column's index number
		// trimming all value just in case.
		String columnColor = columns[0].trim();
		String columnGenre = columns[9].trim();
		
		// Using "columns.length" instead of a number as some value in "movie_title"
		// have comma making the length of the columns index not fixed.
		// Color and Genre is unaffected as it appears before "movie_title" columns
		// while movie_facebook_likes always in the final column.
		float columnLikes = Float.parseFloat(columns[columns.length - 1].trim());
		
		// Checks whether color is "Color" or "Black and White" before storing.
		if (columnColor.equals("Color") || columnColor.equals("Black and White")){
			genre.set(columnGenre);
			likes.set(columnLikes);
			context.write(genre, likes);
			// Output : ("Genre" , "Like of this genre")
		}
	}
}
