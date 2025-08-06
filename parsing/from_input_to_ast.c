/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   from_input_to_ast.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mausperg <mausperg@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/28 19:31:38 by yuawang           #+#    #+#             */
/*   Updated: 2025/08/05 15:18:26 by mausperg         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

t_token	*from_input_to_token(char *prompt)
{
	char	*input;
	t_list	*list_arg;
	t_token	*token_arg;

	input = take_user_input(prompt);
	if (!input)
	{
		//ft_putstr_fd("exit\n", STDOUT_FILENO);
		clean_exit(global_holder()->exit_code);
	}
	list_arg = split_input(&input);
	token_arg = token_argument(&list_arg);
	if (!token_arg)
		return (NULL);
	return (token_arg);
}

t_sh_prompt	*from_input_to_ast(char *prompt)
{
	t_token		*arg;
	t_sh_prompt	*ast;
	t_idx		idx;

	arg = from_input_to_token(prompt);
	if (!arg)
		return (NULL);
	idx.j = count_token(arg);
	if (order_the_tree(arg, 0, idx.j, 0) == ERROR_CASE)
		return (gc_free_context(TOKEN), NULL);
	ast = gc_malloc(sizeof(t_sh_prompt), AST);
	idx.i = 0;
	if (build_ast(arg, ast, 0, idx) == ERROR_CASE)
	{
		gc_free_context(TOKEN);
		return (gc_free_context(AST), NULL);
	}
	if (syntax_pipe_left(ast) == ERROR_CASE)
	{
		gc_free_context(TOKEN);
		gc_free_context(AST);
		return (NULL);
	}
	gc_free_context(TOKEN);
	return (ast);
}

int	count_token(t_token *arg)
{
	int		count;

	count = 0;
	while (arg[count].content != NULL)
		count++;
	return (count);
}
// // Helper function to print indentation
// void	print_indent(int depth)
// {
// 	int	i;

// 	i = 0;
// 	while (i < depth)
// 	{
// 		printf("  ");
// 		i++;
// 	}
// }

// // Helper function to print the AST structure with full details
// void	print_ast(t_sh_prompt *node, int depth)
// {
// 	int	i;

// 	if (!node)
// 	{
// 		print_indent(depth);
// 		printf("NULL\n");
// 		return ;
// 	}
// 	print_indent(depth);
// 	printf("NODE [depth=%d]:\n", depth);
// 	print_indent(depth);
// 	printf("├─ Type: ");
// 	if (node->type == COMMAND)
// 		printf("COMMAND\n");
// 	else if (node->type == PIPE)
// 		printf("PIPE\n");
// 	else if (node->type == INPUT_REDIR)
// 		printf("INPUT_REDIR (<)\n");
// 	else if (node->type == OUTPUT_REDIR)
// 		printf("OUTPUT_REDIR (>)\n");
// 	else if (node->type == APPEND_REDIR)
// 		printf("APPEND_REDIR (>>)\n");
// 	else if (node->type == HERE_DOC)
// 		printf("HERE_DOC (<<)\n");
// 	else
// 		printf("UNKNOWN (%d)\n", node->type);
// 	print_indent(depth);
// 	printf("├─ Args: ");
// 	if (node->arg)
// 	{
// 		printf("[");
// 		i = 0;
// 		while (node->arg[i])
// 		{
// 			printf("\"%s\"", node->arg[i]);
// 			if (node->arg[i + 1])
// 				printf(", ");
// 			i++;
// 		}
// 		printf("]\n");
// 	}
// 	else
// 		printf("NULL\n");
// 	print_indent(depth);
// 	printf("├─ Left child:\n");
// 	if (node->left)
// 		print_ast(node->left, depth + 1);
// 	else
// 	{
// 		print_indent(depth + 1);
// 		printf("NULL\n");
// 	}
// 	print_indent(depth);
// 	printf("└─ Right child:\n");
// 	if (node->right)
// 		print_ast(node->right, depth + 1);
// 	else
// 	{
// 		print_indent(depth + 1);
// 		printf("NULL\n");
// 	}
// }

// int	main(void)
// {
// 	t_sh_prompt	*ast;

// 	printf("🧪 TESTING from_input_to_ast FUNCTION\n");
// 	printf("=====================================\n");
// 	printf("Type commands to see the AST output\n");
// 	printf("Type 'exit' to quit\n\n");

// 	while (1)
// 	{
// 		ast = from_input_to_ast("minishell> ");

// 		if (ast)
// 		{
// 			printf("\n✅ AST built successfully!\n");
// 			printf("\n🌳 AST STRUCTURE:\n");
// 			print_ast(ast, 0);
// 			printf("\n");

// 			// Clean up
// 			gc_free_context(AST);
// 			gc_free_context(TOKEN);
// 		}
// 		else
// 		{
// 			printf("❌ Failed to build AST (syntax error or empty input)\n\n");
// 		}
// 	}

// 	gc_free_all();
// 	return (0);
// }
